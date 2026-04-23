#include <iostream>
#include <vector>
#include "../src/feature_gen.h"

static bool check_feature_bounds(const HaarFeature& f) {
    if (f.x < 0 || f.y < 0 || f.w <= 0 || f.h <= 0) return false;
    if (f.x + f.w > IMG_WIDTH) return false;
    if (f.y + f.h > IMG_HEIGHT) return false;

    if (f.type == 0 && (f.w % 2 != 0)) return false;
    if (f.type == 1 && (f.h % 2 != 0)) return false;
    if (f.type == 2 && (f.w % 3 != 0)) return false;
    if (f.type == 3 && (f.h % 3 != 0)) return false;
    if (f.type == 4 && ((f.w % 2 != 0) || (f.h % 2 != 0))) return false;

    return (f.type >= 0 && f.type <= 4);
}

int main() {
    std::vector<HaarFeature> pool;
    feature_pool(pool);

    if (pool.empty()) {
        std::cerr << "Test failed: feature pool is empty." << std::endl;
        return 1;
    }

    int type_counts[5] = {0, 0, 0, 0, 0};
    for (const auto& f : pool) {
        if (!check_feature_bounds(f)) {
            std::cerr << "Test failed: invalid feature generated."
                      << " type=" << f.type
                      << " x=" << f.x
                      << " y=" << f.y
                      << " w=" << f.w
                      << " h=" << f.h << std::endl;
            return 1;
        }
        type_counts[f.type]++;
    }

    for (int i = 0; i < 5; ++i) {
        if (type_counts[i] == 0) {
            std::cerr << "Test failed: no features generated for type " << i << std::endl;
            return 1;
        }
    }

    unsigned char pixels[IMG_PIXELS] = {0};
    for (int y = 0; y < IMG_HEIGHT; ++y) {
        for (int x = 0; x < IMG_WIDTH; ++x) {
            pixels[y * IMG_WIDTH + x] = static_cast<unsigned char>(x + y);
        }
    }

    int ii[IMG_PIXELS] = {0};
    integral_image(pixels, ii);

    int checks = 0;
    for (size_t i = 0; i < pool.size() && checks < 100; i += 17) {
        int response1 = feature_evaluate(pool[i], ii);
        int response2 = feature_evaluate(pool[i], ii);
        if (response1 != response2) {
            std::cerr << "Test failed: feature evaluation is not deterministic."
                      << " type=" << pool[i].type
                      << " x=" << pool[i].x
                      << " y=" << pool[i].y
                      << " w=" << pool[i].w
                      << " h=" << pool[i].h
                      << " r1=" << response1
                      << " r2=" << response2 << std::endl;
            return 1;
        }
        checks++;
    }

    std::cout << "feature_pool test passed. generated=" << pool.size()
              << ", sampled evaluations=" << checks << std::endl;
    return 0;
}
