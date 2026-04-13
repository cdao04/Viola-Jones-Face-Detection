#ifndef EFDS_TYPES_H
#define EFDS_TYPES_H

/* Data types for this token:
		image_subwindow: rectangular image region
		PTIS: pointer to image sub-window
		IIS: indexed image sub-window; type is ordered pair (I, k)
*/

/* Represents one grayscale image subwindow. It sotres the width of the image
   the height of the image, and a pointer to the grayscale pixle buffer. */
struct image_subwindow {
	int width;				// number of columns
	int height;				// number of rows
	unsigned char* data;	// pointer to grayscale pixel data


	/* Could add data ownership here or incorporate in actor */



	// Constructor
	image_subwindow(int w, int h, unsigned char* d)
		: width(w), height(h), data(d) {}
};

using PTIS = image_subwindow*;

/* Token passed between classifiers. It stores the ordered pair (I, k), where
   I = PTIS and k = input image index. */
struct IIS {
	PTIS subwindow;		// pointer to image
	int index;			// index of input image

	// Constructor
	IIS(PTIS sw, int k)
		: subwindow(sw), index(k) {}
};

#endif

