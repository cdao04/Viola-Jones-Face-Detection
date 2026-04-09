#ifndef FEATURE_GEN_H
#define FEATURE_GEN_H

#include <vector>
#include "data_selection.h"

/*
    generate the pool of Haar-like feature
    evaluate them efficiently with the integral image

    5 feature types:
        type 0: 2-rectangle horizontal  (left - right)
        type 1: 2-rectangle vertical    (top - bottom)
        type 2: 3-rectangle horizontal  (left + right - center)
		type 3: 3-rectangle vertical	(top + bottom - center)
        type 4: 4-rectangle diagonal    (top left + bottom right - top right - bottom left)

    integral image:
        II(x, y) : sum of all pixels above and to the left of (x, y)
*/

struct HaarFeature {
    int type;   /* feature type: 0, 1 , 2, 3, 4 */
    int x, y;   /* top-left pixzel position */
    int w, h;   /* width and height of feature window */
};

/*  integral_image()

    compute the integral image 

    inputs:
        pixels      : pixel buffer

    outputs:
        ii          : array of integral image at each pixel (must be allocated)
                    : size is IMG_PIXELS (should be same size as pixels)
*/

void integral_image(const unsigned char* pixels, int* ii);

/*  feature_pool()

    generates all possible features, call only once

    outputs:
        pool        : vector with all possible Haar features

    returns:
        total number of features generated (pool size)
*/

void feature_pool(std::vector<HaarFeature>& pool);

/* feature_evaluate()

    evaluates a feature on an integral image

    inputs:
        feature     : feature to evaluate
        ii          : image to evaluate on

    returns:
        feature response
*/

int feature_evaluate(const HaarFeature& feature, const int* ii);

#endif
