#include "classifier_cascade.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

static bool load_txt_image_24x24(const string& image_txt_path,
                                 unsigned char* pixels_out) {
    ifstream fin(image_txt_path);
    if (!fin.is_open()) {
        cerr << "ERROR: could not open image txt file: " << image_txt_path << endl;
        return false;
    }

    string line;
    int index = 0;
    while (getline(fin, line)) {
        for (char& c : line) {
            if (c == ',') {
                c = ' ';
            }
        }

        stringstream ss(line);
        int value = 0;
        while (ss >> value) {
            if (index >= IMG_PIXELS) {
                cerr << "ERROR: image txt has more than " << IMG_PIXELS << " values" << endl;
                return false;
            }

            if (value < 0) value = 0;
            if (value > 255) value = 255;
            pixels_out[index++] = static_cast<unsigned char>(value);
        }
    }

    if (index != IMG_PIXELS) {
        cerr << "ERROR: image txt has " << index << " values, expected " << IMG_PIXELS << endl;
        return false;
    }

    return true;
}

int main(int argc, char** argv) {
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <config_directory> <image_txt_24x24>" << endl;
        return 1;
    }

    const char* config_directory = argv[1];
    const string image_txt_path = argv[2];

    ClassifierCascade cascade;
    if (load_cascade(config_directory, cascade) < 0) {
        cerr << "ERROR: failed to load cascade from " << config_directory << endl;
        return 1;
    }

    unsigned char pixels[IMG_PIXELS];
    if (!load_txt_image_24x24(image_txt_path, pixels)) {
        return 1;
    }

    int prediction = evaluate_cascade(cascade, pixels);

    cout << "num_stages " << cascade.num_stages << endl;
    cout << "prediction " << prediction << endl;
    cout << "label " << (prediction == 1 ? "FACE" : "NON_FACE") << endl;

    return 0;
}
