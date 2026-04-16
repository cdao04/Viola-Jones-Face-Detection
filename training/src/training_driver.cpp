#include "classifier_cascade.h"
#include "config.h"
#include "adaboost.h"
#include "data_selection.h"
#include "feature_gen.h"
#include <vector>

int main(int argc, char **argv) {
	char *face_dataset = "../data/project-dataset/training/face";
	char *nonface_dataset = "../data/project-dataset/training/non-face";
	char *config_directory = "./config"
	
	//define CascadeParameters
	CascadeParameters parameters;

	parameters.max_stage = 1; //These are hard coded
	parameters.M = 1;
	parameters.target_detection_rate = 0.9;
	parameters.max_false_positive_rate = 0.5;
	parameters.target_overall_fp = 0.1;
	parameters.config_directory = config_directory;

	//load sample data
	std::vector<Sample>& samples;
	int sample_count = load_data(face_dataset, nonface_dataset, samples);
	if (sample_count < 0) {
		cerr << "Driver - Could not load samples" << endl;
		return -1;
	}
	
	//load faces/nonfaces into separate vectors
	std::vector<Sample> faces;
	std::vector<Sample> nonfaces;

	for (x = 0; x < sample_count; x++) {
		x.label == 1 ? faces.push_back(x) : nonfaces.push_back(x);
	}
	//create all features
	std::vector<HaarFeature>features;
	feature_pool(features);

	//run train_cascade
	ClassifierCascade cascade;
	int stages_trained = train_cascade(parameters, faces, nonfaces, features, casacade);
	if (stages_trained == -1) {
		cerr << "Driver - Error in cascade training" << endl;
		return -1;
	}

	//save cascade to file in config_directory
	int save = save_cascade(cascade, config_directory);
	if (save == -1) {
		cerr << "Driver - Could not save cascade to file" << endl;
		return -1;
	}
	
	return 0;
}
