#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>
#include <map>
#include <algorithm>
#include <dirent.h>
#include <sys/stat.h>
#include "efds_graph.h"
#include "../../training/src/data_selection.h"

using namespace std;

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

    struct stat st;
    if (stat(directory.c_str(), &st) != 0 || !S_ISDIR(st.st_mode)) {
        cerr << "ERROR: directory does not exist: " << directory << endl;
        return -1;
    }

    DIR *dir = opendir(directory.c_str());
    if (!dir) {
        cerr << "ERROR: could not open directory: " << directory << endl;
        return -1;
    }

    vector<string> file_list;
    struct dirent *entry;
    while ((entry = readdir(dir)) != nullptr) {
        string name(entry->d_name);
        if (name == "." || name == "..") continue;
        if (name.size() < 4 || name.substr(name.size() - 4) != ".txt") continue;

        string filepath = directory + "/" + name;

		// use stat to check if regular file (DT_REG does not work locally)
        struct stat entry_st;
        if (stat(filepath.c_str(), &entry_st) != 0 || !S_ISREG(entry_st.st_mode)) continue;

        file_list.push_back(filepath);
    }
    closedir(dir);

    // sort for consistent ordering
    sort(file_list.begin(), file_list.end());

    int count = 0;
    for (const auto& filepath : file_list) {
        Sample sample;
        sample.label = -1;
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

    // Destroy graph BEFORE reading the accept/reject files.
    // iis_sink only flushes its fopen'd output files when its destructor
    // runs fclose, so we must delete the graph first or we'll read empty
    // files into the results map.
    delete graph;

    // Build combined F/NF results file from the per-stage accept/reject outputs
    map<int, string> results;
    ifstream acc(accept_file);
    int idx;

    while (acc >> idx) results[idx] = "F";

    for (int i = 0; i < n; i++) {
        char rpath[512];
        snprintf(rpath, 512, "%s_stage_%d.txt", reject_file, i);
        ifstream rej(rpath);
        while (rej >> idx) {
            if (!results.count(idx)) results[idx] = "NF";
        }
    }

    ofstream out("results.txt");
    for (map<int, string>::iterator it = results.begin(); it != results.end(); ++it) {
        out << it->first << " " << it->second << "\n";
    }

    cout << "Done." << endl;
    cout << "Accepted images written to: " << accept_file << endl;
    cout << "Rejected images written to: " << reject_file << "_stage_[i].txt" << endl;
    cout << "Combined F/NF results written to: results.txt" << endl;

    return 0;
}
