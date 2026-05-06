#include "classifier_cascade.h"
#include "config.h"
#include "feature_gen.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <limits>
#include <string>
#include <sys/stat.h>

using namespace std;


int evaluate_strong_classifier(const StrongClassifier& sc,
                                const unsigned char* pixels) {

    int ii[IMG_PIXELS];
    integral_image(pixels, ii);

    double score = 0.0;
    for (const auto& wc : sc.weak_classifiers) {
        double response = (double)feature_evaluate(wc.feature, ii);
        int h = (wc.polarity * response < wc.polarity * wc.threshold) ? +1 : -1;
        score += wc.weight * (double)h;
    }

    return (score >= sc.decision_threshold) ? 1 : 0;
}


int evaluate_cascade(const ClassifierCascade& cascade,
                     const unsigned char* pixels) {
    for (const auto& stage : cascade.stages) {
        if (evaluate_strong_classifier(stage, pixels) == 0) {
            return 0;   /* rejected — abort sub-window */
        }
    }
    return 1;           /* passed all stages — accepted as face */
}

double build_strong_classifier(const vector<WeakClassifier>& weak_classifiers,
                               int stage_index,
                               double target_detection_rate,
                               const vector<Sample>& validation_samples,
                               StrongClassifier& sc) {
    if (weak_classifiers.empty() || validation_samples.empty()) {
        cerr << "ERROR: build_strong_classifier: empty input at stage "
             << stage_index << endl;
        return -1.0;
    }

    sc.weak_classifiers = weak_classifiers;
    sc.stage_index = stage_index;

    /* precompute scores for every validation sample */
    int n = (int)validation_samples.size();
    vector<double> scores(n, 0.0);

    for (int i = 0; i < n; i++) {
        int ii[IMG_PIXELS];
        integral_image(validation_samples[i].pixels, ii);

        for (const auto& wc : weak_classifiers) {
            double response = (double)feature_evaluate(wc.feature, ii);
            int h = (wc.polarity * response < wc.polarity * wc.threshold) ? +1 : -1;
            scores[i] += wc.weight * (double)h;
        }
    }

    /* candidate thresholds: all unique score values, sorted high to low */
    vector<double> candidates = scores;
    sort(candidates.begin(), candidates.end(), greater<double>());
    candidates.erase(unique(candidates.begin(), candidates.end()),
                     candidates.end());

    /* also include the default AdaBoost threshold */
    double alpha_sum = 0.0;
    for (const auto& wc : weak_classifiers) alpha_sum += wc.weight;
    candidates.push_back(0.5 * alpha_sum);
    sort(candidates.begin(), candidates.end(), greater<double>());

    /* count positives and negatives */
    int num_pos = 0, num_neg = 0;
    for (const auto& s : validation_samples) {
        if (s.label == 1) num_pos++;
        else              num_neg++;
    }

    if (num_pos == 0) {
        cerr << "ERROR: build_strong_classifier: no positive validation samples" << endl;
        return -1.0;
    }

    /* sweep from strict to permissive; pick the highest threshold that
       still meets target_detection_rate */
    double chosen_threshold = candidates.back();
    double chosen_fp_rate   = 1.0;

    for (double t : candidates) {
        int tp = 0, fp = 0;
        for (int i = 0; i < n; i++) {
            int accepted = (scores[i] >= t) ? 1 : 0;
            if (validation_samples[i].label == 1 && accepted) tp++;
            if (validation_samples[i].label == 0 && accepted) fp++;
        }

        double detection_rate = (double)tp / (double)num_pos;
        double fp_rate        = (num_neg > 0) ? (double)fp / (double)num_neg : 0.0;

        if (detection_rate >= target_detection_rate) {
            chosen_threshold = t;
            chosen_fp_rate   = fp_rate;
            break;
        }
    }

    sc.decision_threshold = chosen_threshold;

    /* log chosen rates */
    int tp_final = 0;
    for (int i = 0; i < n; i++)
        if (validation_samples[i].label == 1 && scores[i] >= chosen_threshold) tp_final++;

    cout << "  Stage " << stage_index
         << ": threshold=" << chosen_threshold
         << "  detection="  << (double)tp_final / num_pos
         << "  FP rate="    << chosen_fp_rate << endl;


	//debug prints
	
// add prints here
cout << "  decision_threshold: " << chosen_threshold << endl;
cout << "  alpha_sum (weight_sum): " << alpha_sum << endl;
cout << "  default AdaBoost threshold (0.5 * alpha_sum): " << 0.5 * alpha_sum << endl;

// score distribution
vector<double> face_scores, nonface_scores;
for (int i = 0; i < n; i++) {
    if (validation_samples[i].label == 1) face_scores.push_back(scores[i]);
    else nonface_scores.push_back(scores[i]);
}
sort(face_scores.begin(), face_scores.end());
sort(nonface_scores.begin(), nonface_scores.end());

cout << "  face scores    - min: " << face_scores.front()
     << " max: " << face_scores.back()
     << " median: " << face_scores[face_scores.size()/2] << endl;
cout << "  nonface scores - min: " << nonface_scores.front()
     << " max: " << nonface_scores.back()
     << " median: " << nonface_scores[nonface_scores.size()/2] << endl;
cout << "  num_pos: " << num_pos << " num_neg: " << num_neg << endl;



    return chosen_fp_rate;
}


int train_cascade(const CascadeParameters& parameters,
                  const vector<Sample>& faces,
                  const vector<Sample>& non_faces,
                  const vector<HaarFeature>& feature_pool,
                  ClassifierCascade& cascade) {

    cascade.stages.clear();
    cascade.num_stages                  = 0;
    cascade.overall_false_positive_rate = 1.0;
    cascade.overall_detection_rate      = 1.0;

    if (faces.empty() || non_faces.empty()) {
        cerr << "ERROR: train_cascade: empty training data" << endl;
        return -1;
    }

    /* current negative set — starts as all non-faces, shrinks each stage
       to only those that survive the cascade so far */
    vector<Sample> current_negatives = non_faces;

    /* adaboost() takes a non-const feature pool reference */
    vector<HaarFeature> fp = feature_pool;

    for (int stage = 0; stage < parameters.max_stages; stage++) {

        if (current_negatives.empty()) {
            cout << "INFO: train_cascade: no negatives survive at stage "
                 << stage << ", stopping." << endl;
            break;
        }

        cout << "=== Training stage " << stage
             << " | positives=" << faces.size()
             << "  negatives="  << current_negatives.size() << " ===" << endl;

        /* assemble training set: all faces + current hard negatives */
        vector<Sample> training_samples;
        training_samples.reserve(faces.size() + current_negatives.size());
        training_samples.insert(training_samples.end(), faces.begin(), faces.end());
        training_samples.insert(training_samples.end(),
                                current_negatives.begin(), current_negatives.end());

        /* run AdaBoost */
        vector<WeakClassifier> weak_classifiers;
        if (adaboost(training_samples, fp, parameters.M, weak_classifiers) < 0) {
            cerr << "ERROR: train_cascade: adaboost failed at stage " << stage << endl;
            return -1;
        }

        /* build and threshold-tune the strong classifier for this stage */
        StrongClassifier sc;
        double stage_fp = build_strong_classifier(weak_classifiers,
                                                  stage,
                                                  parameters.target_detection_rate,
                                                  training_samples,
                                                  sc);
        if (stage_fp < 0.0) {
            cerr << "ERROR: train_cascade: build_strong_classifier failed at stage "
                 << stage << endl;
            return -1;
        }

        cascade.stages.push_back(sc);
        cascade.num_stages = (int)cascade.stages.size();
        cascade.overall_false_positive_rate *= stage_fp;
        cascade.overall_detection_rate      *= parameters.target_detection_rate;

        cout << "  Overall FP so far: " << cascade.overall_false_positive_rate
             << " | target: "           << parameters.target_overall_fp << endl;

        /* write config files for this stage */
        if (parameters.config_directory) {
            if (save_cascade(cascade, parameters.config_directory) < 0) {
                cerr << "WARNING: could not write config at stage " << stage << endl;
            }
        }

        /* check stopping condition */
        if (cascade.overall_false_positive_rate <= parameters.target_overall_fp) {
            cout << "INFO: train_cascade: target overall FP rate reached, done." << endl;
            break;
        }

        /* bootstrapping */
        vector<Sample> next_negatives;
        for (const auto& sample : non_faces) {
            if (evaluate_cascade(cascade, sample.pixels) == 1) {
                next_negatives.push_back(sample);
            }
        }

		/* debug print for training */
		cout << "Bootstrapping: " << next_negatives.size() << " negatives collected for next stage" << endl;
        current_negatives = move(next_negatives);
	}
    return cascade.num_stages;
}


int save_cascade(const ClassifierCascade& cascade,
                 const char* config_directory) {
    if (!config_directory) {
        cerr << "ERROR: save_cascade: null config_directory" << endl;
        return -1;
    }

    mkdir(config_directory, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH);

    /* write weak classifiers for each stage via config.h */
    for (const auto& sc : cascade.stages) {
        if (write_config(sc.weak_classifiers, sc.stage_index, config_directory) != 0) {
            cerr << "ERROR: save_cascade: write_config failed for stage "
                 << sc.stage_index << endl;
            return -1;
        }
    }

    /* write cascade-level metadata:    */
    char meta_path[256];
    snprintf(meta_path, sizeof(meta_path), "%s/cascade.cfg", config_directory);

    FILE* fp = fopen(meta_path, "w");
    if (!fp) {
        cerr << "ERROR: save_cascade: could not open " << meta_path << endl;
        return -1;
    }

    fprintf(fp, "num_stages %d\n",                    cascade.num_stages);
    fprintf(fp, "overall_false_positive_rate %f\n",   cascade.overall_false_positive_rate);
    fprintf(fp, "overall_detection_rate %f\n",        cascade.overall_detection_rate);

    for (const auto& sc : cascade.stages) {
        fprintf(fp, "stage %d threshold %f\n", sc.stage_index, sc.decision_threshold);
    }

    fclose(fp);
    chmod(meta_path, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    return 0;
}


int load_cascade(const char* config_directory,
                 ClassifierCascade& cascade) {
    if (!config_directory) {
        cerr << "ERROR: load_cascade: null config_directory" << endl;
        return -1;
    }

    cascade.stages.clear();

    /* read cascade-level metadata */
    char meta_path[256];
    snprintf(meta_path, sizeof(meta_path), "%s/cascade.cfg", config_directory);

    FILE* fp = fopen(meta_path, "r");
    if (!fp) {
        cerr << "ERROR: load_cascade: could not open " << meta_path << endl;
        return -1;
    }

    int num_stages = 0;
    fscanf(fp, "num_stages %d\n",                   &num_stages);
    fscanf(fp, "overall_false_positive_rate %lf\n", &cascade.overall_false_positive_rate);
    fscanf(fp, "overall_detection_rate %lf\n",      &cascade.overall_detection_rate);

    /* read per-stage thresholds into a temporary array */
    vector<double> thresholds(num_stages, 0.0);
    for (int i = 0; i < num_stages; i++) {
        int idx = 0;
        fscanf(fp, "stage %d threshold %lf\n", &idx, &thresholds[idx]);
    }
    fclose(fp);

    cascade.num_stages = num_stages;

    /* read weak classifiers for each stage via config.h */
    for (int s = 0; s < num_stages; s++) {
        char config_path[256];
		//fix: %s/config_%d.txt -> %s/stage_%d.cfg
        snprintf(config_path, sizeof(config_path),
                 "%s/stage_%d.cfg", config_directory, s);

        StrongClassifier sc;
        sc.stage_index        = s;
        sc.decision_threshold = thresholds[s];

        if (read_config(config_path, sc.weak_classifiers) != 0) {
            cerr << "ERROR: load_cascade: read_config failed for stage " << s << endl;
            return -1;
        }

        cascade.stages.push_back(sc);
    }

    return 1;
}
