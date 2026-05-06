#include "data_selection.h"

#include <dirent.h>
#include <sys/stat.h>
#include <fstream>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;


/* Reads a text image file and load a Sample object 
   Returns true if the file is loaded succesfully */
static bool load_sample_file(const string& filepath, int label, Sample& sample) {
	ifstream fin(filepath);
	if (!fin.is_open()) {
		return false;
	}

	// set label
	sample.label = label;

	// replace commas with spaces
	string line;
	int index = 0;
	while (getline(fin, line)) {
		for (char &c : line) {
			if (c == ',') {
				c = ' ';
			}
		}

		stringstream ss(line);
		int value;

		// read the pixel value and store it
		while (ss >> value) {
			if (index >= IMG_PIXELS) {
				return false;
			}
		
			// make sure values are valid grayscale range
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


/* Loads all files from a directory and assign it the given label for each sample.
   Returns the number of successsfully loaded samples or -1 if the directory does not exist */
static int load_dir_sample(const string& directory, int label, vector<Sample>& total_samples) {
	// check if directory exists
	struct stat st;
	if (stat(directory.c_str(), &st) != 0 || !S_ISDIR(st.st_mode)) {
		return -1;
	}

	int count = 0;

	// iterate through directory and load sample files
	DIR *dir = opendir(directory.c_str());
	if (!dir) {
		return -1;
	}

	struct dirent *entry;
	while ((entry = readdir(dir)) != nullptr) {
		if (string(entry->d_name) == "." || string(entry->d_name) == "..") {
			continue;
		}

		string filepath = directory + "/" + string(entry->d_name);

		// use stat to check if it's a regular file
    	struct stat entry_st;
    	if (stat(filepath.c_str(), &entry_st) != 0 || !S_ISREG(entry_st.st_mode)) {
        	continue;
    	}

		Sample sample;
		// check is sample is able to be loaded
		if (load_sample_file(filepath, label, sample)) {
			total_samples.push_back(sample);
			count++;		// increment count
		} else {
			cerr << "WARNING: failed to load sample file " << filepath << endl;
		}
	}

	closedir(dir);
	return count;
}


/* Loads all sample data (faces and nonfaces) in to total_samples. 
   The function will return the number of successfully uploaded samples */
int load_data(const string& face_directory,
              const string& nonface_directory,
              vector<Sample>& total_samples) {
	// clear any previously stored values (if any)
	total_samples.clear();

	// load face samples
	int face_count = load_dir_sample(face_directory, 1, total_samples);
	if (face_count < 0) {
		cerr << "ERROR: could not load face directory " << face_directory << endl;
		return -1;
	}

	// load non-face samples
	int nonface_count = load_dir_sample(nonface_directory, 0, total_samples);
	if (nonface_count < 0) {
		cerr << "ERROR: could not load nonface directory " << nonface_directory << endl;
		return -1;
	}

	return face_count + nonface_count;
}
