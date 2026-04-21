#include "config.h"
#include <iostream>
#include <vector>

using namespace std;

int main() {
    // Create some dummy weak classifiers
    vector<WeakClassifier> wc_write;

    WeakClassifier wc1;
    wc1.feature.type = 1;
    wc1.feature.x    = 3;
    wc1.feature.y    = 5;
    wc1.feature.w    = 4;
    wc1.feature.h    = 2;
    wc1.threshold    = 0.5231;
    wc1.polarity     = 1;
    wc1.weight       = 0.3412;
    wc_write.push_back(wc1);

    WeakClassifier wc2;
    wc2.feature.type = 0;
    wc2.feature.x    = 1;
    wc2.feature.y    = 2;
    wc2.feature.w    = 6;
    wc2.feature.h    = 4;
    wc2.threshold    = 0.6123;
    wc2.polarity     = -1;
    wc2.weight       = 0.2891;
    wc_write.push_back(wc2);

    // Test write_config
    cout << "Writing config..." << endl;
    int write_result = write_config(wc_write, 0, ".");
    if (write_result != 0) {
        cerr << "ERROR: write_config failed" << endl;
        return 1;
    }
    cout << "Write successful" << endl;

    // Test read_config
    cout << "Reading config..." << endl;
    vector<WeakClassifier> wc_read;
    int read_result = read_config("./config_0.txt", wc_read);
    if (read_result != 0) {
        cerr << "ERROR: read_config failed" << endl;
        return 1;
    }
    cout << "Read successful" << endl;

    // Verify round-trip
    if (wc_read.size() != wc_write.size()) {
        cerr << "ERROR: size mismatch - wrote " << wc_write.size()
             << " but read " << wc_read.size() << endl;
        return 1;
    }

    bool passed = true;
    for (int i = 0; i < (int)wc_write.size(); i++) {
        cout << "\nClassifier " << i << ":" << endl;

        // check each field
        if (wc_read[i].feature.type != wc_write[i].feature.type) {
            cerr << "  ERROR: type mismatch - wrote " << wc_write[i].feature.type
                 << " but read " << wc_read[i].feature.type << endl;
            passed = false;
        } else {
            cout << "  type:      " << wc_read[i].feature.type << " ✓" << endl;
        }

        if (wc_read[i].feature.x != wc_write[i].feature.x) {
            cerr << "  ERROR: x mismatch - wrote " << wc_write[i].feature.x
                 << " but read " << wc_read[i].feature.x << endl;
            passed = false;
        } else {
            cout << "  x:         " << wc_read[i].feature.x << " ✓" << endl;
        }

        if (wc_read[i].feature.y != wc_write[i].feature.y) {
            cerr << "  ERROR: y mismatch - wrote " << wc_write[i].feature.y
                 << " but read " << wc_read[i].feature.y << endl;
            passed = false;
        } else {
            cout << "  y:         " << wc_read[i].feature.y << " ✓" << endl;
        }

        if (wc_read[i].feature.w != wc_write[i].feature.w) {
            cerr << "  ERROR: w mismatch - wrote " << wc_write[i].feature.w
                 << " but read " << wc_read[i].feature.w << endl;
            passed = false;
        } else {
            cout << "  w:         " << wc_read[i].feature.w << " ✓" << endl;
        }

        if (wc_read[i].feature.h != wc_write[i].feature.h) {
            cerr << "  ERROR: h mismatch - wrote " << wc_write[i].feature.h
                 << " but read " << wc_read[i].feature.h << endl;
            passed = false;
        } else {
            cout << "  h:         " << wc_read[i].feature.h << " ✓" << endl;
        }

        if (wc_read[i].polarity != wc_write[i].polarity) {
            cerr << "  ERROR: polarity mismatch - wrote " << wc_write[i].polarity
                 << " but read " << wc_read[i].polarity << endl;
            passed = false;
        } else {
            cout << "  polarity:  " << wc_read[i].polarity << " ✓" << endl;
        }

        // use small epsilon for floating point comparison
        if (abs(wc_read[i].threshold - wc_write[i].threshold) > 1e-4) {
            cerr << "  ERROR: threshold mismatch - wrote " << wc_write[i].threshold
                 << " but read " << wc_read[i].threshold << endl;
            passed = false;
        } else {
            cout << "  threshold: " << wc_read[i].threshold << " ✓" << endl;
        }

        if (abs(wc_read[i].weight - wc_write[i].weight) > 1e-4) {
            cerr << "  ERROR: weight mismatch - wrote " << wc_write[i].weight
                 << " but read " << wc_read[i].weight << endl;
            passed = false;
        } else {
            cout << "  weight:    " << wc_read[i].weight << " ✓" << endl;
        }
    }

    if (passed) {
        cout << "\nAll tests passed!" << endl;
    } else {
        cerr << "\nSome tests failed!" << endl;
        return 1;
    }

    return 0;
}
