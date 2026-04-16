#ifndef WEAK_CLASSIFIER_H
#define WEAK_CLASSIFIER_H

#include "../../training/src/adaboost.h"
#include "../../training/src/feature_gen.h"
#include "../../training/src/data_selection.h"

/* Applies a weak classifier to a sample object
   The process:
   		(1) Compute the integral image
		(2) Evaluate the selected feature from a list of N features
		(3) Apply the threshold and polarity

   The function will return either 1 (face) or -1 (non-face) */
int weak_classify_sample(const WeakClassifier& wc, const Sample& sample);


#endif


