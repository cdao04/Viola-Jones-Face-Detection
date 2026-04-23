#include <iostream>
#include "../src/feature_gen.h"

// Adjust these if your project uses different image dimensions
#ifndef IMG_WIDTH
#define IMG_WIDTH 24
#endif
#ifndef IMG_HEIGHT
#define IMG_HEIGHT 24
#endif

int main() {
    // 1. Create a 24x24 image with all pixels = 1
    unsigned char pixels[IMG_WIDTH * IMG_HEIGHT] = {0};
    for (int i = 0; i < IMG_WIDTH * IMG_HEIGHT; ++i) pixels[i] = 1;

    // 2. Compute integral image
    int ii[IMG_WIDTH * IMG_HEIGHT] = {0};
    integral_image(pixels, ii);

    // 3. Define a larger Haar feature: 2-rectangle horizontal at (0,0), size 24x24
    HaarFeature feature;
    feature.type = 0; // 2-rectangle horizontal
    feature.x = 0;
    feature.y = 0;
    feature.w = 24;
    feature.h = 24;

    // 4. Evaluate feature
    int response = feature_evaluate(feature, ii);
    std::cout << "Feature response: " << response << std::endl;

    // 5. Check expected value
    // For a 2-rectangle horizontal feature, left = 12x24=288, right = 12x24=288, all pixels=1, so response = 288 - 288 = 0
    int expected = 0;
    if (response == expected) {
        std::cout << "Test passed!" << std::endl;
    } else {
        std::cout << "Test failed! Expected " << expected << ", got " << response << std::endl;
    }

    return 0;
}