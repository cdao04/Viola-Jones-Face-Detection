#include "feature_gen.h"
#include "data_selection.h"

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
            ii[curr_index] = pixel + above + left - diag; 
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
					if (w % 2 == 0) {
						pool.push_back({0, x, y, w, h});					
					}

					//if 2-rectangle vertical...
					if (h % 2 == 0) {
						pool.push_back({1, x, y, w, h});
					}	

					//if 3-rectangle horizontal...
					if (w % 3 == 0) {
						pool.push_back({2, x, y, w, h});
					}

					//if 3-rectangle vertical...
					if (h % 3 == 0) {
						pool.push_back({3, x, y, w, h});
					}

					//if 4-rectangle...
					if (w % 2 == 0 && h % 2 == 0) {
						pool.push_back({4, x, y, w, h});
					}
				}
			}
		}
	}
}

int feature_evaluate(const HaarFeature& feature, const int* ii) {
        int x = feature.x;
        int y = feature.y;
        int w = feature.w;
        int h = feature.h;

	auto sum_portion = [&](int x1, int y1, int x2, int y2) -> int {
		// Use integral image rectangle sum formula
		// (x1, y1): top-left (inclusive), (x2, y2): bottom-right (exclusive)
		int A = (x1 > 0 && y1 > 0) ? ii[(y1-1) * IMG_WIDTH + (x1-1)] : 0;
		int B = (y1 > 0) ? ii[(y1-1) * IMG_WIDTH + (x2-1)] : 0;
		int C = (x1 > 0) ? ii[(y2-1) * IMG_WIDTH + (x1-1)] : 0;
		int D = ii[(y2-1) * IMG_WIDTH + (x2-1)];
		return D - B - C + A;
	};
	switch (feature.type) {
		case 0: {//2-rectangle horizontal
			int width_split = w / 2;
			int left = sum_portion(x, y, x+width_split, y+h);
			fprintf(stderr, "Left sum: %d\n", left);
			int right = sum_portion(x+width_split, y, x+w, y+h);
			fprintf(stderr, "Right sum: %d\n", right);
 
			return left - right;						
		}			
		case 1: { //2-rectangle vertical
			int height_split = h / 2;
			int top = sum_portion(x, y, x+w, y+height_split);
			int bottom = sum_portion(x, y+height_split, x+w, y+h);

			return top - bottom;
		}
		case 2: { //3-rectangle horizontal
			int width_split = w / 3;
			int left = sum_portion(x, y, x+width_split, y+h);
			int center = sum_portion(x+width_split, y, x+(2*width_split), y+h);
			int right = sum_portion(x+(2*width_split), y, x+w, y+h);

			return left + right - center;
		}
		case 3: { //3-rectangle vertical
			int height_split = h / 3;
			int top = sum_portion(x, y, x+w, y+height_split);
			int center = sum_portion(x, y+height_split, x+w, y+(2*height_split));
			int bottom = sum_portion(x, y+(2*height_split), x+w, y+h);

			return top + bottom - center;
		}
		case 4: { //4-rectangle
			int width_split = w / 2;
			int height_split = h / 2;
			int top_left = sum_portion(x, y, x+width_split, x+height_split);
			int top_right = sum_portion(x+width_split, y, x+w, y+height_split);
			int bottom_left = sum_portion(x, y+height_split, x+width_split, y+h);
			int bottom_right = sum_portion(x+width_split, y+height_split, x+w, y+h);

			return top_left + bottom_right - top_right - bottom_left;


		}	
		default: return -1; //Should not happen
	}	
	return -1;
}
