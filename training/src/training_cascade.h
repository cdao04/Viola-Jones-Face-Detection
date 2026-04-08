#ifndef TRAINING_CASCADE.H
#define TRAINING_CASCADE.H

#include <vector>
#include "strong_classifier.h"
#include "data_selection.h"

/*

    top-level program for full cascade training process
    trains each cascade stage sequentially, after each stage is trained:
        - misclassified non-face samples are used as negative training set for next stage (bootstrapping)
        - keep all face samples at all stages
        - each stage described by config.h

    training finishes when we've reached N stages or the false positive rate falls below our target
*/

struct CascadeParameters{
    int M;                          /* number of stages */
    int N;                          /* number of classifiers */
    double target_detection;        /* minimum per stage detection rate */
    double target_false_positive;   /* maximum false positive rate */
    double target_overall_fp;       /* target overall false positive rate */
    const char* config_directory;   /* path for all configuration files */
}

/* cascade()

    runs the entire cascade process

    inputs:
        parameters          : all cascade parameters
        faces               : face training samples
        non_faces           : non-face training samples

    outputs:
        stages              : vector of trained classifiers per stage
        (config files written to parameters.config_directory)

    returns:
        number of stages completed, or -1 on error
*/

int cascade(const CascadeParameters& parameters,
            const std::vector<Sample>& faces,
            const std::vector<Sample>& non_faces,
            std::vector<StrongClassifier>& stages);

#endif
