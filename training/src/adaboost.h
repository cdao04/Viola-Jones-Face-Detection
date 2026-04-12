#ifndef ADABOOST_H
#define ADABOOST_H

#include <vector>
#include "data_selection.h"
#include "feature_gen.h"

/* 

    implements the AdaBoost algorithm
    selects and weights N classifiers over M rounds

    weak classifier defined by Haar feature, threshold t, and polarity p
    for a sample x, h(x) = 1 if p * response(x) < pt, else 0

    for each round:
    1. normalize the weight distribution
    2. evaluate the error for each feature in the feature pool
    3. search pool for the feature with lowest weighted error
    4. update the weights of each feature

    results in a vector of N weak classifiers and their weights

*/

struct WeakClassifier{
    HaarFeature feature;    /* single feature used in this classifier. from feature_gen */
    int threshold;          /* decision threshold */
    int polarity;           /* 1 or -1 */
    int weight;             /* weight of feature */
};

/* adaboost()

    runs M rounds of the adaboost algorithm

    inputs:
        samples             : labeled samples
        feature_pool        : all candidate Haar features
        M                   : number of training rounds

    outputs:
        weak_classifiers    : vector of weak classifiers with boosted weights

    returns:
        1 on success, -1 on error
*/

int adaboost(std::vector<Sample>& samples, 
             std::vector<HaarFeature>& feature_pool, 
             int M, 
             std::vector<WeakClassifier>& weak_classifiers);


struct FeatureResponse{
    double response;       /* feature response value */
    int label;             /* true label of the sample */
    double weight;         /* weight of the sample */
};

#endif
