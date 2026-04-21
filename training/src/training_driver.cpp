#include "classifier_cascade.h"
#include "config.h"
#include "adaboost.h"
#include "data_selection.h"
#include "feature_gen.h"
#include <vector>

using namespace std;

int main(int argc, char **argv) {
	const char *face_dataset = "../data/project-dataset/training/face-txt";
	const char *nonface_dataset = "../data/project-dataset/training/non-face-txt";
	const char *config_directory = "./config";
	
	//define CascadeParameters
	CascadeParameters parameters;

	parameters.max_stages = 1; //These are hard coded
	parameters.M = 1;
	parameters.target_detection_rate = 0.9;
	parameters.max_false_positive_rate = 0.5;
	parameters.target_overall_fp = 0.1;
	parameters.config_directory = config_directory;

	//load sample data
	std::vector<Sample> samples;
	int sample_count = load_data(face_dataset, nonface_dataset, samples);
	if (sample_count < 0) {
		cerr << "Driver - Could not load samples" << endl;
		return -1;
	}

	cout << "Successfully loaded sample data" << endl;
	//load faces/nonfaces into separate vectors
	std::vector<Sample> faces;
	std::vector<Sample> nonfaces;

	for (int x = 0; x < sample_count; x++) {
		samples[x].label == 1 ? faces.push_back(samples[x]) : nonfaces.push_back(samples[x]);
	}
	printf("Number of face datapoints: %lu\n", faces.size());
	printf("Number of non-face datapoints: %lu\n", nonfaces.size());
	
	//create all features
	printf("Creating feature pool...\n");
	std::vector<HaarFeature>features;
	feature_pool(features);
	printf("Feature pool creation complete, feature count = %lu\n", features.size());
	//run train_cascade
	printf("Begin training\n");
	ClassifierCascade cascade;
	int stages_trained = train_cascade(parameters, faces, nonfaces, features, cascade);
	if (stages_trained == -1) {
		cerr << "Driver - Error in cascade training" << endl;
		return -1;
	}
	printf("Training complete!\n");
	//save cascade to file in config_directory
	int save = save_cascade(cascade, config_directory);
	if (save == -1) {
		cerr << "Driver - Could not save cascade to file" << endl;
		return -1;
	}
	
	printf("Results saved in %s\n", config_directory);
	return 0;
}
