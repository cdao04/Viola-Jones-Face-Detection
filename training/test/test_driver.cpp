#include "classifier_cascade.h"
#include "config.h"
#include "adaboost.h"
#include "data_selection.h"
#include "feature_gen.h"

#include <vector>
#include <cstdlib>
#include <iostream>
#include <chrono>

using namespace std;


/* Evaluate performance */
static void evaluate_design_space(const ClassifierCascade& cascade,
                                  const vector<Sample>& samples) {
    int total_faces = 0;  
    int detected_faces = 0;
    int total_nonfaces = 0;
    int false_positives = 0;
    int false_negatives = 0;
	int correct = 0;
    int total = samples.size();

    long long Tpos = 0;
    int Npos = 0;    
	long long Tavg = 0;
	int Navg = 0;

    // loop through all samples
    for (const auto& s : samples) {
        auto start = chrono::high_resolution_clock::now();

        // run cascade classifier
        int pred = evaluate_cascade(cascade, s.pixels);
		auto end = chrono::high_resolution_clock::now();

		long long elapsed_us =
    		chrono::duration_cast<chrono::microseconds>(end - start).count();

		Tavg += elapsed_us;
		Navg++;

		if (pred == s.label) {
            correct++;
        }

        // track detection statistics
        if (s.label == 1) {
            total_faces++;
            if (pred == 1) {
                detected_faces++;
            } else {
				false_negatives++;
			}
        } else {
            total_nonfaces++;
            if (pred == 1) {
                false_positives++;
            }
        }

		// count latency for accepted face detection
        if (pred == 1) {
            Tpos += elapsed_us;
    		Npos++;
        }
    }

    // compute metrics
    double detection_rate =
        (total_faces > 0) ? (double)detected_faces / total_faces : 0.0;

    double false_positive_rate =
        (total_nonfaces > 0) ? (double)false_positives / total_nonfaces : 0.0;

    double pos_latency =
        (Npos > 0) ? (double)Tpos / Npos : 0.0;

	double avg_latency =
    	(Navg > 0) ? (double)Tavg / Navg : 0.0;

	double accuracy =
        (total > 0) ? (double)correct / total : 0.0;

	// convert time to ms instead of us
	double pos_latency_ms = pos_latency / 1000.0;
	double avg_latency_ms = avg_latency / 1000.0;

    // print results
	printf("TOTAL_SAMPLES: %d\n", total);
    printf("CORRECT: %d\n", correct);
    printf("ACCURACY: %.2f\n", 100.0 * accuracy);

    printf("FALSE_POSITIVES: %d\n", false_positives);
    printf("FALSE_NEGATIVES: %d\n", false_negatives);

    printf("DETECTION_RATE: %.4f\n", detection_rate);
    printf("FALSE_POSITIVE_RATE: %.4f\n", false_positive_rate);

    printf("POSITIVE_LATENCY_AVG_MS: %.4f\n", pos_latency_ms);
	printf("TOTAL_LATENCY_AVG_MS: %.4f\n", avg_latency_ms);
    printf("N_POSITIVE_DETECTIONS: %d\n", Npos);
}


int main(int argc, char **argv) {
	if (argc < 2) {
        printf("Usage: ./test_driver.exe <M>\n");
        return -1;
    }

    // number of weak classifiers per stage
    int M = atoi(argv[1]);

    const char *face_dataset =
        "../../../dataset/training-sets/face-full";
    const char *nonface_dataset =
        "../../../dataset/training-sets/nonface-full";

	const char *face_eval_dataset = "../../../dataset/training-sets/face-eval";

	const char *nonface_eval_dataset = "../../../dataset/training-sets/face-eval";

    // directory where trained cascade configs will be saved
    const char *config_directory = "./config";

    printf("WEAK_CLASSIFIERS_PER_STAGE: %d\n", M);

    // load all dataset
    vector<Sample> samples;
    int sample_count = load_data(face_dataset, nonface_dataset, samples);
    if (sample_count < 0) {
        cerr << "Error loading data\n";
        return -1;
    }

    // separate face and non-faces datasets
    vector<Sample> faces;
    vector<Sample> nonfaces;

    for (auto& s : samples) {
        if (s.label == 1) {
            faces.push_back(s);
        } else {
            nonfaces.push_back(s);
        }
    }

	// take every other sample to keep diversity
	vector<Sample> faces_reduced, nonfaces_reduced;
	for (int i = 0; i < (int)faces.size(); i += 2)
    	faces_reduced.push_back(faces[i]);
	for (int i = 0; i < (int)nonfaces.size(); i += 2)
    	nonfaces_reduced.push_back(nonfaces[i]);
	faces = faces_reduced;
	nonfaces = nonfaces_reduced;

		
    vector<Sample> test;
	int eval_count = load_data(face_eval_dataset, nonface_eval_dataset, test);
	if (eval_count < 0) {
		cerr << "Error loading evaluation data\n";
		return -1;
	}

	// print
    printf("TRAIN FACES: %zu\n", faces.size());
    printf("TRAIN NONFACES: %zu\n", nonfaces.size());

	int eval_faces = 0;
	int eval_nonfaces = 0;
	for (const auto& s : test) {
		if (s.label == 1) eval_faces++;
		else eval_nonfaces++;
	}
    printf("EVAL FACES: %d\n", eval_faces);
    printf("EVAL NONFACES: %d\n", eval_nonfaces);

    // generate feature pool
    vector<HaarFeature> features;
    feature_pool(features);

    printf("FEATURE_COUNT: %lu\n", features.size());

    // setup cascade parametes
    CascadeParameters params;
    params.max_stages = 1;                // fixed for ITS (only testing M)
    params.M = M;                         // variable we are experimenting with
	params.target_detection_rate = 0.99;
    params.max_false_positive_rate = 0.5;
    params.target_overall_fp = 0.1;
    params.config_directory = config_directory;

    // train cascade
    ClassifierCascade cascade;
    int stages = train_cascade(params, faces, nonfaces, features, cascade);

    if (stages < 0) {
        cerr << "Training failed\n";
        return -1;
    }

    printf("STAGES_TRAINED: %d\n", stages);

    // evaluate performance
    printf("\n=== TEST RESULTS ===\n");

    evaluate_design_space(cascade, test);

    return 0;
}


