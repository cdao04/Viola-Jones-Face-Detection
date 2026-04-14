#include <iostream>
#include <fstream>
#include "../../src/efds_types.h"

using namespace std;

/* Simple text-based image loader */
PTIS load_image_from_text(const char* filename) {
	ifstream file(filename);

	if (!file.is_open()) {
        cerr << "Error: could not open file " << filename << endl;
        return nullptr;
    }

	const int w = 24;
	const int h = 24;

	unsigned char* data = new unsigned char[w * h];

	int value;
    char comma;

	for (int i = 0; i < w * h; i++) {
		file >> value;
		data[i] = (unsigned char)value;

		if (file.peek() == ',') {
            file >> comma;
        }
	}

	return new image_subwindow(w, h, data);
}

int main(int argc, char **argv) {
	if (argc < 2) {
		cerr << "Usage: " << argv[0] << " <input_image.txt>" << endl;
        return 1;
	}

	PTIS img = load_image_from_text(argv[1]);
	IIS t1(img, 1);

	// copy token
	IIS t2 = t1;

	cout << "Index t1: " << t1.index << endl;
    cout << "Index t2: " << t2.index << endl;

    cout << "Same pointer: " << (t1.subwindow == t2.subwindow) << endl;

    cout << "Width: " << t1.subwindow->width << endl;
    cout << "Height: " << t1.subwindow->height << endl;

    cout << "First pixel: " << (int)t1.subwindow->data[0] << endl;

    return 0;
}

