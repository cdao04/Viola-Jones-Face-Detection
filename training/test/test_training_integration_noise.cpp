#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "../src/data_selection.h"
#include "../src/feature_gen.h"
#include "../src/adaboost.h"

namespace fs = std::filesystem;

struct Scenario {
    std::string name;
    int noise_amplitude;
    int bright_value;
    int dark_value;
    int split_jitter;
    int patch_strength;
    int patch_size;
    int alternate_orientation_period;
    int train_per_class;
    int test_per_class;
    double min_train_accuracy;
    double min_test_accuracy;
};

static unsigned int hash_u32(int a, int b, int c) {
    unsigned int v = static_cast<unsigned int>(a) * 73856093u;
    v ^= static_cast<unsigned int>(b) * 19349663u;
    v ^= static_cast<unsigned int>(c) * 83492791u;
    return v;
}

static int deterministic_noise(int x, int y, int sample_id, int amplitude) {
    unsigned int v = hash_u32(x + 1, y + 1, sample_id + 1);
    const int span = (2 * amplitude) + 1;
    return static_cast<int>(v % static_cast<unsigned int>(span)) - amplitude;
}

static int deterministic_range(int key_a, int key_b, int key_c, int min_val, int max_val) {
    unsigned int v = hash_u32(key_a + 1, key_b + 1, key_c + 1);
    int span = max_val - min_val + 1;
    return min_val + static_cast<int>(v % static_cast<unsigned int>(span));
}

static bool write_noisy_txt_image(const fs::path& path,
                                  bool face_pattern,
                                  int sample_id,
                                  int bright_value,
                                  int dark_value,
                                  int noise_amplitude,
                                  int split_jitter,
                                  int patch_strength,
                                  int patch_size,
                                  int alternate_orientation_period) {
    std::ofstream fout(path.string());
    if (!fout.is_open()) return false;

    int split = (IMG_WIDTH / 2) + deterministic_range(sample_id, 11, 7, -split_jitter, split_jitter);
    if (split < 2) split = 2;
    if (split > IMG_WIDTH - 2) split = IMG_WIDTH - 2;

    bool use_vertical_pattern = (alternate_orientation_period > 0) &&
                                (sample_id % alternate_orientation_period == 0);

    int patch_x = deterministic_range(sample_id, 23, 31, 0, IMG_WIDTH - patch_size);
    int patch_y = deterministic_range(sample_id, 47, 19, 0, IMG_HEIGHT - patch_size);
    int patch_sign = deterministic_range(sample_id, 13, 29, 0, 1) == 0 ? -1 : 1;

    for (int y = 0; y < IMG_HEIGHT; ++y) {
        for (int x = 0; x < IMG_WIDTH; ++x) {
            int base;
            if (use_vertical_pattern) {
                base = face_pattern
                    ? ((y < split) ? bright_value : dark_value)
                    : ((y < split) ? dark_value : bright_value);
            } else {
                base = face_pattern
                    ? ((x < split) ? bright_value : dark_value)
                    : ((x < split) ? dark_value : bright_value);
            }

            int value = base + deterministic_noise(x, y, sample_id, noise_amplitude);

            bool in_patch = (x >= patch_x && x < patch_x + patch_size &&
                             y >= patch_y && y < patch_y + patch_size);
            if (in_patch) {
                value += patch_sign * patch_strength;
            }

            if (value < 0) value = 0;
            if (value > 255) value = 255;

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
    int feature_value = feature_evaluate(wc.feature, ii);
    return (wc.polarity * feature_value < wc.polarity * wc.threshold) ? 1 : -1;
}

static double compute_accuracy(const WeakClassifier& wc, const std::vector<Sample>& samples) {
    int correct = 0;
    for (const auto& sample : samples) {
        int expected = (sample.label == 1) ? 1 : -1;
        if (predict(wc, sample) == expected) {
            correct++;
        }
    }
    return static_cast<double>(correct) / static_cast<double>(samples.size());
}

static bool run_scenario(const Scenario& scenario) {
    fs::path base = fs::temp_directory_path() / ("enee408m_training_integration_noise_" + scenario.name);
    fs::path train_face_dir = base / "train" / "face";
    fs::path train_nonface_dir = base / "train" / "nonface";
    fs::path test_face_dir = base / "test" / "face";
    fs::path test_nonface_dir = base / "test" / "nonface";

    std::error_code ec;
    fs::remove_all(base, ec);
    fs::create_directories(train_face_dir, ec);
    if (ec) {
        std::cerr << "Failed to create face dir: " << ec.message() << std::endl;
        return false;
    }
    fs::create_directories(train_nonface_dir, ec);
    fs::create_directories(test_face_dir, ec);
    fs::create_directories(test_nonface_dir, ec);
    if (ec) {
        std::cerr << "Failed to create nonface dir: " << ec.message() << std::endl;
        return false;
    }

    for (int i = 0; i < scenario.train_per_class; ++i) {
        if (!write_noisy_txt_image(train_face_dir / ("f" + std::to_string(i) + ".txt"),
                                   true,
                                   i,
                                   scenario.bright_value,
                                   scenario.dark_value,
                                   scenario.noise_amplitude,
                                   scenario.split_jitter,
                                   scenario.patch_strength,
                                   scenario.patch_size,
                                   scenario.alternate_orientation_period) ||
            !write_noisy_txt_image(train_nonface_dir / ("n" + std::to_string(i) + ".txt"),
                                   false,
                                   i + 1000,
                                   scenario.bright_value,
                                   scenario.dark_value,
                                   scenario.noise_amplitude,
                                   scenario.split_jitter,
                                   scenario.patch_strength,
                                   scenario.patch_size,
                                   scenario.alternate_orientation_period)) {
            std::cerr << "Failed to write synthetic noisy training dataset." << std::endl;
            return false;
        }
    }

    for (int i = 0; i < scenario.test_per_class; ++i) {
        if (!write_noisy_txt_image(test_face_dir / ("f" + std::to_string(i) + ".txt"),
                                   true,
                                   i + 2000,
                                   scenario.bright_value,
                                   scenario.dark_value,
                                   scenario.noise_amplitude,
                                   scenario.split_jitter,
                                   scenario.patch_strength,
                                   scenario.patch_size,
                                   scenario.alternate_orientation_period) ||
            !write_noisy_txt_image(test_nonface_dir / ("n" + std::to_string(i) + ".txt"),
                                   false,
                                   i + 3000,
                                   scenario.bright_value,
                                   scenario.dark_value,
                                   scenario.noise_amplitude,
                                   scenario.split_jitter,
                                   scenario.patch_strength,
                                   scenario.patch_size,
                                   scenario.alternate_orientation_period)) {
            std::cerr << "Failed to write synthetic noisy dataset." << std::endl;
            return false;
        }
    }

    std::vector<Sample> train_samples;
    int loaded_train = load_data(train_face_dir.string(), train_nonface_dir.string(), train_samples);
    int expected_train = scenario.train_per_class * 2;
    if (loaded_train != expected_train || train_samples.size() != static_cast<size_t>(expected_train)) {
        std::cerr << "Scenario " << scenario.name << " failed: expected "
                  << expected_train << " training samples, got " << loaded_train << std::endl;
        return false;
    }

    std::vector<Sample> test_samples;
    int loaded_test = load_data(test_face_dir.string(), test_nonface_dir.string(), test_samples);
    int expected_test = scenario.test_per_class * 2;
    if (loaded_test != expected_test || test_samples.size() != static_cast<size_t>(expected_test)) {
        std::cerr << "Scenario " << scenario.name << " failed: expected "
                  << expected_test << " testing samples, got " << loaded_test << std::endl;
        return false;
    }

    std::vector<HaarFeature> feature_pool = {
        {0, 0, 0, IMG_WIDTH, IMG_HEIGHT},
        {1, 0, 0, IMG_WIDTH, IMG_HEIGHT}
    };

    std::vector<WeakClassifier> weak_classifiers;
    int rc = adaboost(train_samples, feature_pool, 1, weak_classifiers);
    if (rc != 1 || weak_classifiers.size() != 1) {
        std::cerr << "Scenario " << scenario.name
                  << " failed: adaboost did not produce one weak classifier." << std::endl;
        return false;
    }

    const WeakClassifier& wc = weak_classifiers[0];
    double train_accuracy = compute_accuracy(wc, train_samples);
    double test_accuracy = compute_accuracy(wc, test_samples);

    if (train_accuracy < scenario.min_train_accuracy || test_accuracy < scenario.min_test_accuracy) {
        std::cerr << "Scenario " << scenario.name << " failed: accuracy below threshold."
                  << " train_accuracy=" << train_accuracy
                  << " test_accuracy=" << test_accuracy
                  << " expected_train>=" << scenario.min_train_accuracy
                  << " expected_test>=" << scenario.min_test_accuracy
                  << " feature_type=" << wc.feature.type << std::endl;
        return false;
    }

    std::cout << "scenario " << scenario.name << " passed."
              << " train=" << loaded_train
              << " test=" << loaded_test
              << " train_accuracy=" << train_accuracy
              << " test_accuracy=" << test_accuracy
              << " feature_type=" << wc.feature.type << std::endl;

    fs::remove_all(base, ec);
    return true;
}

int main() {
    std::vector<Scenario> scenarios = {
        {"easy", 20, 220, 20, 1, 0, 4, 0, 6, 6, 0.95, 0.95},
        {"medium", 45, 220, 35, 4, 20, 6, 5, 6, 6, 0.65, 0.60},
        {"hard", 70, 210, 45, 7, 35, 8, 3, 8, 8, 0.55, 0.50},
        {"low_contrast", 30, 155, 95, 5, 20, 6, 2, 8, 8, 0.50, 0.45}
    };

    for (const auto& scenario : scenarios) {
        if (!run_scenario(scenario)) {
            return 1;
        }
    }

    std::cout << "all noise integration scenarios passed." << std::endl;
    return 0;
}
