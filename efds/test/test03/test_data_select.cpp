#include <iostream>
#include <vector>
#include "../../training/src/data_selection.h"

using namespace std;


int main(int argc, char** argv) {
        if (argc < 3) {
                cerr << "ERROR: missing arguments" << endl;
                return 1;
        }

        string face_dir = argv[1];
        string nonface_dir = argv[2];

        vector<Sample> samples;

        int count = load_data(face_dir, nonface_dir, samples);

        if (count < 0) {
                cerr << "ERROR: failed to load data" << endl;
                return 1;
        }

        cout << "TOTAL_SAMPLES " << count << endl;

        // print first sample data
        if (!samples.empty()) {
                // check face
                cout << "FIRST_LABEL " << samples[0].label << endl;
                cout << "F_1_PIXEL " << (int)samples[0].pixels[0] << endl;

                // check nonface
                cout << "SECOND_LABEL " << samples[1].label << endl;
        		cout << "NF_1_PIXEL " << (int)samples[1].pixels[0] << endl;
        }

        return 0;
}
