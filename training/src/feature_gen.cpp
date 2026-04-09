#include "feature_gen.h"
#include "data_selection.h"

using namespace std;
namespace fs = std::filesystem;

void integral_image(const unsigned char* pixels, int* ii) {
    for (int y = 0; y < IMG_HEIGHT; y++) {
        for (int x = 0; x < IMG_WIDTH; x++) {
            int curr_index = y * IMG_WIDTH + x;
            int pixel = (int)pixels[curr_index];

            //Get values from neighbors
            int above = (y > 0) ? ii[(y-1) * IMG_WIDTH + x] : 0;
            int left  = (x > 0) ? ii[y * IMG_WIDTH + (x-1)] : 0;
            int diag  = (y > 0 && x > 0) ? ii[(y-1) * IMG_WIDTH + (x-1)] : 0;

			//Put values together + subtract shared diagonal
            ii[idx] = pixel + above + left - diag;
        }
    }
}

void feature_pool(std::vector<HaarFeature>& pool) {
	for (int y = 0; y < IMG_HEIGHT; y++) {
		for (int x = 0; x < IMG_WIDTH; x++) {
			for (int h = 1; h + y <= IMG_HEIGHT; h++) {
				for (int w = 1; w + x <= IMG_WIDTH; w++) {
					//For each feature type it falls under, create new feature
					
					//if 2-rectangle horizontal...

					//if 2-rectangle vertical...

					//if 3-rectangle horizontal...

					//if 3-rectangle vertical...

					//if 4-rectangle...
				}
			}
		}
	}
}

int feature_evaluate(const HaarFeature& feature, const int* ii) {
	return 0;
}
