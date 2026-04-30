#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>
#include <filesystem>
#include "efds_graph.h"
#include "../../training/src/data_selection.h"

using namespace std;
namespace fs = std::filesystem;

static bool load_sample(const string& filepath, Sample& sample) {
    ifstream fin(filepath);
    if (!fin.is_open()) {
        return false;
    }

    // replace commas with spaces
    string line;
    int index = 0;
    while (getline(fin, line)) {
        for (char& c : line) {
            if (c == ',') c = ' ';
        }

        stringstream ss(line);
        int value;
        while (ss >> value) {
            if (index >= IMG_PIXELS) {
                return false;
            }
            if (value < 0)   value = 0;
            if (value > 255) value = 255;
            sample.pixels[index++] = (unsigned char)value;
        }
    }

    fin.close();
    return (index == IMG_PIXELS);
}

static int load_samples(const string& directory, vector<Sample>& samples) {
    samples.clear();

    if (!fs::exists(directory) || !fs::is_directory(directory)) {
        cerr << "ERROR: directory does not exist: " << directory << endl;
        return -1;
    }

    int count = 0;
    for (const auto& entry : fs::directory_iterator(directory)) {
        if (!entry.is_regular_file()) continue;
        if (entry.path().extension() != ".txt") continue;

        Sample sample;
        sample.label = -1;  // At this point label is unknown, so set to -1
        string filepath = entry.path().string();

        if (load_sample(filepath, sample)) {
            samples.push_back(sample);
            count++;
        } else {
            cerr << "WARNING: failed to load " << filepath << endl;
        }
    }

    return count;
}

int main(int argc, char **argv) {
    if (argc != 6) {
        cerr << "Usage: detect <image_dir> <config_dir> <accept_file> <reject_file> <num_stages>" << endl;
        return 1;
    }

    char *image_dir   = argv[1];
    char *config_dir  = argv[2];
    char *accept_file = argv[3];
    char *reject_file = argv[4];
    int n             = atoi(argv[5]);

    if (n <= 0) {
        cerr << "ERROR: num_stages must be greater than 0" << endl;
        return 1;
    }

    // Load samples from image directory
    vector<Sample> samples;
    int count = load_samples(string(image_dir), samples);
    if (count < 0) {
        cerr << "ERROR: could not load samples from " << image_dir << endl;
        return 1;
    }
    if (samples.empty()) {
        cerr << "ERROR: no samples loaded" << endl;
        return 1;
    }

    cout << "Loaded " << count << " samples" << endl;
    cout << "Running EFDS with " << n << " stage(s)..." << endl;

    // Construct and run graph
    efds_graph *graph = new efds_graph(samples, config_dir,
            accept_file, reject_file, n);

    graph->scheduler();

    delete graph;

    cout << "Done." << endl;
    cout << "Accepted images written to: " << accept_file << endl;
    cout << "Rejected images written to: " << reject_file << "_stage_[i].txt" << endl;

    return 0;
}
