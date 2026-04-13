#ifndef CLASSIFIER_CASCADE_H
#define CLASSIFIER_CASCADE_H

#include <vector>
#include <string>
#include "data_selection.h"
#include "adaboost.h"

/*

    defines the full EFDS as a cascade of strong classifier actors

    cascade chains them so that:
        - a reject at any stage immediately discards the sub-window
        - only sub-windows passing all stages are accepted as faces
*/

struct StrongClassifier {
    std::vector<WeakClassifier> weak_classifiers;   /* from adaboost() */
    double decision_threshold;                      /* tuned to hit target_detection_rate */
    int stage_index;                                /* position in the cascade (0-indexed) */

};

struct ClassifierCascade {
    std::vector<StrongClassifier> stages;   /* ordered cascade actors */
    int num_stages;                         /* number of trained stages */
    double overall_false_positive_rate;     /* tracked across training */
    double overall_detection_rate;          /* tracked across training */
};

struct CascadeParameters {
    int max_stages;                     /* maximum number of cascade stages */
    int M;                              /* AdaBoost rounds per stage */
    double target_detection_rate;       /* minimum per-stage detection rate (e.g. 0.99) */
    double max_false_positive_rate;     /* maximum per-stage false positive rate (e.g. 0.50) */
    double target_overall_fp;           /* stop training when overall FP falls below this */
    const char* config_directory;       /* directory to write per-stage config files */
};


/*  build_strong_classifier()

   trains one StrongClassifier actor for a given cascade stage.
   runs AdaBoost for M rounds, then tunes the decision threshold
   downward until target_detection_rate is met on validation samples

   inputs:
       weak_classifiers        : output from adaboost()
       stage_index             : which cascade stage this is
       target_detection_rate   : minimum detection rate to hit via threshold tuning
       validation_samples      : held-out samples used only for threshold tuning

   outputs:
       sc                      : assembled and tuned StrongClassifier actor

   returns:
       false positive rate on validation_samples, or -1.0 on error
   */

double build_strong_classifier(const std::vector<WeakClassifier>& weak_classifiers,
                               int stage_index,
                               double target_detection_rate,
                               const std::vector<Sample>& validation_samples,
                               StrongClassifier& sc);


/* 
   evaluate_strong_classifier()

   runs one StrongClassifier actor on a single pixel buffer, returns accept or reject

   inputs:
       sc          : the strong classifier actor
       pixels      : 24x24 grayscale pixel buffer

   returns:
       1 if accepted (face / pass to next stage)
       0 if rejected (non-face / discard sub-window)
*/

int evaluate_strong_classifier(const StrongClassifier& sc,
                               const unsigned char* pixels);


/*  evaluate_cascade()

   runs the full EFDS cascade on a single pixel buffer
   feeds the sub-window through each actor in order
   any rejection terminates evaluation immediately

   inputs:
       cascade     : the trained ClassifierCascade
       pixels      : 24x24 grayscale pixel buffer

   returns:
       1 if accepted by ALL stages (face detected)
       0 if rejected by ANY stage (not a face)
*/

int evaluate_cascade(const ClassifierCascade& cascade,
                     const unsigned char* pixels);


/* train_cascade()

   top-level training loop. builds the full ClassifierCascade by
   training StrongClassifier actors sequentially

   after each stage:
       - run the current cascade on the non-face training set
       - collect false positives, these become negatives for next stage
       - all face samples are kept at every stage

   stops when overall FP rate < parameters.target_overall_fp or parameters.max_stages is reached

   inputs:
       parameters      : all cascade training parameters
       faces           : positive training samples (kept every stage)
       non_faces       : initial negative training samples
       feature_pool    : all candidate Haar features

   outputs:
       cascade         : the fully trained ClassifierCascade
       (config files written to parameters.config_directory)

   returns:
       number of stages trained, or -1 on error
 */

int train_cascade(const CascadeParameters& parameters,
                  const std::vector<Sample>& faces,
                  const std::vector<Sample>& non_faces,
                  const std::vector<HaarFeature>& feature_pool,
                  ClassifierCascade& cascade);


/* 
   save_cascade()  /  load_cascade()

   serialize and deserialize the trained cascade to/from config files
   in parameters.config_directory. one file per stage

   returns:
       1 on success, -1 on error
*/

int save_cascade(const ClassifierCascade& cascade,
                 const char* config_directory);

int load_cascade(const char* config_directory,
                 ClassifierCascade& cascade);

#endif
