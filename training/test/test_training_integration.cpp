#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "../src/data_selection.h"
#include "../src/feature_gen.h"
#include "../src/adaboost.h"

namespace fs = std::filesystem;

static bool write_txt_image(const fs::path& path, bool face_pattern) {
    std::ofstream fout(path.string());
    if (!fout.is_open()) return false;

    for (int y = 0; y < IMG_HEIGHT; ++y) {
        for (int x = 0; x < IMG_WIDTH; ++x) {
            int value;
            if (face_pattern) {
                value = (x < IMG_WIDTH / 2) ? 220 : 20;
            } else {
                value = (x < IMG_WIDTH / 2) ? 20 : 220;
            }

            fout << value;
            if (x < IMG_WIDTH - 1) fout << ",";
        }
        fout << "\n";
    }

    return true;
}

static int predict(const WeakClassifier& wc, const Sample& s) {
    int ii[IMG_PIXELS] = {0};
    integral_image(s.pixels, ii);
    int f = feature_evaluate(wc.feature, ii);
    return (wc.polarity * f < wc.polarity * wc.threshold) ? 1 : -1;
}

int main() {
    fs::path base = fs::temp_directory_path() / "enee408m_training_integration";
    fs::path face_dir = base / "face";
    fs::path nonface_dir = base / "nonface";

    std::error_code ec;
    fs::remove_all(base, ec);
    fs::create_directories(face_dir, ec);
    if (ec) {
        std::cerr << "Failed to create face dir: " << ec.message() << std::endl;
        return 1;
    }
    fs::create_directories(nonface_dir, ec);
    if (ec) {
        std::cerr << "Failed to create nonface dir: " << ec.message() << std::endl;
        return 1;
    }

    if (!write_txt_image(face_dir / "f1.txt", true) ||
        !write_txt_image(face_dir / "f2.txt", true) ||
        !write_txt_image(nonface_dir / "n1.txt", false) ||
        !write_txt_image(nonface_dir / "n2.txt", false)) {
        std::cerr << "Failed to write synthetic dataset." << std::endl;
        return 1;
    }

    std::vector<Sample> samples;
    int loaded = load_data(face_dir.string(), nonface_dir.string(), samples);
    if (loaded != 4 || samples.size() != 4) {
        std::cerr << "Integration test failed: expected 4 loaded samples, got " << loaded << std::endl;
        return 1;
    }

    std::vector<HaarFeature> feature_pool = {
        {0, 0, 0, IMG_WIDTH, IMG_HEIGHT},
        {1, 0, 0, IMG_WIDTH, IMG_HEIGHT}
    };

    std::vector<WeakClassifier> weak_classifiers;
    int rc = adaboost(samples, feature_pool, 1, weak_classifiers);
    if (rc != 1 || weak_classifiers.size() != 1) {
        std::cerr << "Integration test failed: adaboost did not produce one weak classifier." << std::endl;
        return 1;
    }

    const WeakClassifier& wc = weak_classifiers[0];
    int correct = 0;
    for (const auto& s : samples) {
        int expected = (s.label == 1) ? 1 : -1;
        int pred = predict(wc, s);
        if (pred == expected) correct++;
    }

    if (correct < 3) {
        std::cerr << "Integration test failed: low training accuracy " << correct << "/" << samples.size() << std::endl;
        return 1;
    }

    std::cout << "integration test passed. loaded=" << loaded
              << ", correct=" << correct << "/" << samples.size()
              << ", feature_type=" << wc.feature.type << std::endl;

    fs::remove_all(base, ec);
    return 0;
}
