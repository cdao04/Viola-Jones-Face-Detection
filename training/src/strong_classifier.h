#ifndef STRONG_CLASSIFIER.H
#define STRONG_CLASSIFIER.H

#include <vector>
#include "data_selection.h"
#include "adaboost.h"

/*

    combine N classifiers into 1 strong boosted classifiers for 1 cascade stage
    adjust decision threshold to meet target detection rate

    decision rule:
        H(x) = 1 if the sum across the classifiers >= threshold, else 0

    default threshold is 1/2 times the sum of all weights, adjusted 
    lowering threshold reduces false negatives, increases false positives

    output is formatted into a configuration file
*/

struct StrongClassifier{
    std::vector<WeakClassifier> weak_classifiers;       /* weak classifiers from adaboost() */
    double decision_threshold;                          /* adjusted decision threshold */
    int cascade_stage;                                  /* cascade stage */
};

/* build_strong_classifier()

    builds the strong classifier, adjusts threshold

    inputs:
        weak_classifiers        : vector of weak_classifiers, output from adaboost()
        cascade_stage           : which cascade stage we are in
        target_detection        : target detection rate
        testing_samples         : samples used for threshold tuning

    outputs:
        sc                      : assembled strong classifier

    returns:
        false positive rate on testing samples or -1 if error
*/

double build_strong_classifier(const std::vector<WeakClassifier>& weak_classifiers, 
                               int cascade_stage,
                               double target_detection,
                               const std::vector<Sample>& testing_samples, 
                               StrongClassifier& sc);


/* evaluate_strong_classifier()

    applies a strong classifier to a single pixel buffer

    inputs:
        sc                      : strong classifier
        pixels                  : pixel buffer

    returns:
        1 is face, 0 if non-face
*/         

int evaluate_strong_classifer(const StrongClassifier& sc, const unsigned char* pixels);

#endif
