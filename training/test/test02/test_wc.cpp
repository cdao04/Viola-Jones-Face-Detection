#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

#include "../../../efds/src/weak_classifier.h"

using namespace std;

/* Helper function to load a text image into Sample */
bool load_sample_from_txt(const string& filepath, Sample& sample) {
    ifstream fin(filepath);
    if (!fin.is_open()) {
        return false;
    }

    string line;
    int index = 0;

    while (getline(fin, line)) {
        // replace commas with spaces
        for (char& c : line) {
            if (c == ',') c = ' ';
        }

        stringstream ss(line);
        int value;

        while (ss >> value) {
            if (index >= IMG_PIXELS) return false;

        	// check values fall within grayscale bounds
            if (value < 0) { 
				value = 0;
            }
			if (value > 255) {
 				value = 255;
			}

            sample.pixels[index++] = (unsigned char)value;
        }
    }

    fin.close();
    return (index == IMG_PIXELS);
}


int main(int argc, char** argv) {
	if (argc < 2) {
        cerr << "ERROR: missing input file" << endl;
        return 1;
    }
	
	string filepath = argv[1];

    Sample sample;

    // load image
    if (!load_sample_from_txt(filepath, sample)) {
        cerr << "ERROR: failed to load image as a Sample" << endl;
        return 1;
    }

	// create simple weak classifier
    WeakClassifier wc;
    wc.feature = {0, 0, 0, 2, 2};
    wc.threshold = 100.0;
    wc.polarity = 1;
    wc.weight = 1.0;

	// classify
    int result = weak_classify_sample(wc, sample);
    cout << "Classification value: " << result << endl;

	if (result == 1) {
		cout << "Identified as FACE" << endl;	
	} else if (result == -1) {
		cout << "Identified as NON-FACE" << endl;
	} else {
		cout << "INVALID CLASSIFICATION" << endl;
	}

    return 0;
}



