#include "weak_classifier.h"

int weak_classify_sample(const WeakClassifier& wc, const Sample& sample) {
	int i_image[IMG_PIXELS];

	// compute the integral image
	integral_image(sample.pixels, i_image);

	// compute image feature response
	double response = feature_evaluate(wc.feature, i_image);

	// apply weak classifier and return result
	if ((wc.polarity * response) < wc.polarity * wc.threshold) {
		return 1;
	}

	return -1;
}

