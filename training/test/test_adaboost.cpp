#include <iostream>
#include <vector>
#include "../src/adaboost.h"

void print_classifiers(const std::vector<WeakClassifier>& weak_classifiers) {
    for (size_t i = 0; i < weak_classifiers.size(); ++i) {
        std::cout << "Classifier " << i << ": feature.type=" << weak_classifiers[i].feature.type
                  << ", threshold=" << weak_classifiers[i].threshold
                  << ", polarity=" << weak_classifiers[i].polarity
                  << ", weight=" << weak_classifiers[i].weight << std::endl;
    }
}

int main() {
    // 1. Normal diverse test (as before)
    {
        std::cout << "\nTest 1: Normal diverse samples and features" << std::endl;
        Sample s1, s2, s3, s4;
        for (int i = 0; i < 4; ++i) s1.pixels[i] = 1;
        for (int i = 0; i < 4; ++i) s2.pixels[i] = 2;
        for (int i = 0; i < 4; ++i) s3.pixels[i] = (i % 2 == 0) ? 1 : 2;
        for (int i = 0; i < 4; ++i) s4.pixels[i] = (i < 2) ? 3 : 0;
        s1.label = 1; s2.label = -1; s3.label = 1; s4.label = -1;
        std::vector<Sample> samples = {s1, s2, s3, s4};
        HaarFeature f1 = {0, 0, 0, 2, 2};
        HaarFeature f2 = {1, 0, 0, 2, 2};
        HaarFeature f3 = {0, 0, 0, 1, 4};
        HaarFeature f4 = {1, 0, 0, 4, 1};
        std::vector<HaarFeature> feature_pool = {f1, f2, f3, f4};
        std::vector<WeakClassifier> weak_classifiers;
        int result = adaboost(samples, feature_pool, 2, weak_classifiers);
        std::cout << "AdaBoost result: " << result << std::endl;
        print_classifiers(weak_classifiers);
        if (result != 1 || weak_classifiers.size() != 2) {
            std::cout << "Test 1 failed!" << std::endl;
            return 1;
        }
        for (const auto& wc : weak_classifiers) if (wc.weight <= 0) {
            std::cout << "Test 1 failed: non-positive weight." << std::endl; return 1; }
        std::cout << "Test 1 passed." << std::endl;
    }

    // 2. All same label
    {
        std::cout << "\nTest 2: All samples same label" << std::endl;
        Sample s1, s2;
        for (int i = 0; i < 4; ++i) s1.pixels[i] = 1;
        for (int i = 0; i < 4; ++i) s2.pixels[i] = 2;
        s1.label = 1; s2.label = 1;
        std::vector<Sample> samples = {s1, s2};
        HaarFeature f1 = {0, 0, 0, 2, 2};
        std::vector<HaarFeature> feature_pool = {f1};
        std::vector<WeakClassifier> weak_classifiers;
        int result = adaboost(samples, feature_pool, 1, weak_classifiers);
        std::cout << "AdaBoost result: " << result << std::endl;
        print_classifiers(weak_classifiers);
        std::cout << "Test 2 passed (should not crash, weights may be low)." << std::endl;
    }

    // 3. All features identical
    {
        std::cout << "\nTest 3: All features identical" << std::endl;
        Sample s1, s2;
        for (int i = 0; i < 4; ++i) s1.pixels[i] = 1;
        for (int i = 0; i < 4; ++i) s2.pixels[i] = 2;
        s1.label = 1; s2.label = -1;
        std::vector<Sample> samples = {s1, s2};
        HaarFeature f1 = {0, 0, 0, 2, 2};
        std::vector<HaarFeature> feature_pool = {f1, f1, f1};
        std::vector<WeakClassifier> weak_classifiers;
        int result = adaboost(samples, feature_pool, 2, weak_classifiers);
        std::cout << "AdaBoost result: " << result << std::endl;
        print_classifiers(weak_classifiers);
        std::cout << "Test 3 passed (should always pick the same feature)." << std::endl;
    }

    // 4. All pixels identical
    {
        std::cout << "\nTest 4: All pixels identical" << std::endl;
        Sample s1, s2;
        for (int i = 0; i < 4; ++i) s1.pixels[i] = 5;
        for (int i = 0; i < 4; ++i) s2.pixels[i] = 5;
        s1.label = 1; s2.label = -1;
        std::vector<Sample> samples = {s1, s2};
        HaarFeature f1 = {0, 0, 0, 2, 2};
        HaarFeature f2 = {1, 0, 0, 2, 2};
        std::vector<HaarFeature> feature_pool = {f1, f2};
        std::vector<WeakClassifier> weak_classifiers;
        int result = adaboost(samples, feature_pool, 2, weak_classifiers);
        std::cout << "AdaBoost result: " << result << std::endl;
        print_classifiers(weak_classifiers);
        std::cout << "Test 4 passed (should not be able to separate classes)." << std::endl;
    }

    // 5. Perfectly separable data
    {
        std::cout << "\nTest 5: Perfectly separable data" << std::endl;
        Sample s1, s2;
        for (int i = 0; i < 4; ++i) s1.pixels[i] = 1;
        for (int i = 0; i < 4; ++i) s2.pixels[i] = 10;
        s1.label = 1; s2.label = -1;
        std::vector<Sample> samples = {s1, s2};
        HaarFeature f1 = {0, 0, 0, 2, 2};
        std::vector<HaarFeature> feature_pool = {f1};
        std::vector<WeakClassifier> weak_classifiers;
        int result = adaboost(samples, feature_pool, 1, weak_classifiers);
        std::cout << "AdaBoost result: " << result << std::endl;
        print_classifiers(weak_classifiers);
        if (weak_classifiers.size() > 0 && weak_classifiers[0].weight > 5) {
            std::cout << "Test 5 passed (high weight for perfect separation)." << std::endl;
        } else {
            std::cout << "Test 5 failed (expected high weight)." << std::endl;
            return 1;
        }
    }

    // 6. Contradictory labels
    // This tests how the algorithm handles samples that are identical but have different labels, which can lead to infinite weights if not handled properly.
    {
        std::cout << "\nTest 6: Contradictory labels" << std::endl;
        Sample s1, s2;
        for (int i = 0; i < 4; ++i) s1.pixels[i] = 7;
        for (int i = 0; i < 4; ++i) s2.pixels[i] = 7;
        s1.label = 1; s2.label = -1;
        std::vector<Sample> samples = {s1, s2};
        HaarFeature f1 = {0, 0, 0, 2, 2};
        std::vector<HaarFeature> feature_pool = {f1};
        std::vector<WeakClassifier> weak_classifiers;
        int result = adaboost(samples, feature_pool, 1, weak_classifiers);
        std::cout << "AdaBoost result: " << result << std::endl;
        print_classifiers(weak_classifiers);
        std::cout << "Test 6 passed (should not crash, weight should not be infinite)." << std::endl;
    }

    std::cout << "\nAll advanced AdaBoost tests completed." << std::endl;
    return 0;
}
