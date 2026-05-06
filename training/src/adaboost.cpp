
#include "adaboost.h"
#include <algorithm>
#include <cmath>
#include <limits>

int adaboost(std::vector<Sample>& samples,
             std::vector<HaarFeature>& feature_pool,
             int M,
             std::vector<WeakClassifier>& weak_classifiers) {
    // 1. Precompute integral images for all samples
    int num_samples = samples.size();
    // Assume IMG_WIDTH and IMG_HEIGHT are defined globally or via macro
    #ifndef IMG_WIDTH
    #define IMG_WIDTH 24
    #endif
    #ifndef IMG_HEIGHT
    #define IMG_HEIGHT 24
    #endif
    std::vector<std::vector<int>> integral_images(num_samples, std::vector<int>(IMG_WIDTH * IMG_HEIGHT));
    for (int i = 0; i < num_samples; ++i) {
        integral_image(samples[i].pixels, integral_images[i].data());
    }

    // 2. Initialize weights and convert labels to {-1, +1}
    std::vector<double> weights(num_samples);
    int num_positive = 0, num_negative = 0;
    std::vector<int> labels(num_samples);
    for (int i = 0; i < num_samples; ++i) {
        if (samples[i].label == 1) {
            num_positive++;
            labels[i] = 1;
        } else {
            num_negative++;
            labels[i] = -1;
        }
    }
    for (int i = 0; i < num_samples; ++i) {
        if (labels[i] == 1) {
            weights[i] = 1.0 / (2 * num_positive);
        } else {
            weights[i] = 1.0 / (2 * num_negative);
        }
    }

    // 3. Main AdaBoost loop
    for (int m = 0; m < M; ++m) {
        // Normalize weights
        double weight_sum = 0.0;
        for (double w : weights) weight_sum += w;
        for (double& w : weights) w /= weight_sum;

        // Find best weak classifier
        WeakClassifier best_classifier;
        double min_error = std::numeric_limits<double>::max();

		int feature_index = 0;
        for (const auto& feature : feature_pool) {
            if (feature_index % 1000 == 0) {
        		printf("Round %d/%d | Scanning feature %d / %zu\n",
               m + 1, M, feature_index, feature_pool.size());
        		fflush(stdout);
    		}
    		feature_index++;
			// Compute feature responses for all samples
            std::vector<FeatureResponse> responses(num_samples);
            for (int i = 0; i < num_samples; ++i) {
                responses[i].response = feature_evaluate(feature, integral_images[i].data());
                responses[i].label = labels[i];
                responses[i].weight = weights[i];
            }

            // Sort responses by feature value
            std::sort(responses.begin(), responses.end(), [](const FeatureResponse& a, const FeatureResponse& b) {
                return a.response < b.response;
            });

            // Generate candidate thresholds (midpoints between adjacent values)
            std::vector<double> thresholds;
            for (int i = 0; i < num_samples - 1; ++i) {
                double t = (responses[i].response + responses[i + 1].response) / 2.0;
                thresholds.push_back(t);
            }

            // For each threshold and polarity, compute weighted error
            for (double threshold : thresholds) {
                for (int polarity : {+1, -1}) {
                    double error = 0.0;
                    for (int i = 0; i < num_samples; ++i) {
                        int prediction = (polarity * responses[i].response < polarity * threshold) ? +1 : -1;
                        if (prediction != responses[i].label) {
                            error += responses[i].weight;
                        }
                    }
                    if (error < min_error) {
                        min_error = error;
                        best_classifier.feature = feature;
                        best_classifier.threshold = threshold;
                        best_classifier.polarity = polarity;
                    }
                }
            }
        }

        // Clamp min_error for numerical stability
        const double eps = 1e-10;
        if (min_error < eps) min_error = eps;
        if (min_error > 1.0 - eps) min_error = 1.0 - eps;

        // Compute alpha (classifier weight)
        double alpha = 0.5 * std::log((1.0 - min_error) / min_error);
        best_classifier.weight = alpha;

        // Update weights using AdaBoost rule
        for (int i = 0; i < num_samples; ++i) {
            // Compute feature response for this sample using best_classifier
            double fval = feature_evaluate(best_classifier.feature, integral_images[i].data());
            int h = (best_classifier.polarity * fval < best_classifier.polarity * best_classifier.threshold) ? +1 : -1;
            weights[i] = weights[i] * std::exp(-alpha * labels[i] * h);
        }

		// Debug print for training
		printf("Adaboost round %d / %d: Error = %f, Alpha = %f\n", m + 1, M, min_error, alpha);

        weak_classifiers.push_back(best_classifier);
    }

    return 1;
}
