#ifndef DATA_SELECTION_H
#define DATA_SELECTION_H

#include <vector>
#include <string>

/* 
    loads and preprocesses the labeled images from the MIT CBCL dataset
    each image is a 24 x 24 PNG, must be loaded in using enee408mim2txt
 
    data set contains:
    training/face/     : 1944 positive samples  
    training/non-face/ : 3639 negative samples
    testing/face/      :  485 positive samples
    testing/non-face/  :  909 negative samples

*/

#define IMG_WIDTH  24
#define IMG_HEIGHT 24
#define IMG_PIXELS (IMG_WIDTH * IMG_HEIGHT)

/*  a single training or testing sample */
struct Sample{
    unsigned char pixels[IMG_PIXELS];   /* ensure it's grayscale */
    int label;                          /* 1 if face, 0 if non-face */
};

/*  load_data()

    load all images to be used into vector of Samples 
    convert the RGB PNG to a grayscale pixel buffer

    inputs:
        face_directory      : path to the directory of face PNG images
        nonface_directory   : path to the directory of non-face PNG images

    outputs:
        total_samples       : vector containing all the processed samples

    returns:
        total number of samples, or -1 if error occurs

*/

int load_data(const std::string& face_directory,
                const std::string& nonface_directory,
                std::vector<Sample>& total_samples);

#endif
