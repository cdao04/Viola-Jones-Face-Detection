#include "config.h"
#include <stdio.h>
#include <iostream>
#include <sys/stat.h>
using namespace std;

int write_config(const std::vector<WeakClassifier>& wc, int index, const char* directory) {
	char filepath[256];
	int classifier_count = (int)wc.size();
	
	// 4/30/26 changed file name to stage_x.cfg to be consistent
	snprintf(filepath, sizeof(filepath), "%s/stage_%d.cfg", directory, index);

	FILE* fp = fopen(filepath, "w");
	if (fp == NULL) {
		cerr << "write_config: could not open file " << filepath << endl;
		return -1;
	}

	// Write the number of weak classifiers
	fprintf(fp, "count %d\n", classifier_count);
	
	// Write each weak classifier's data
	for (int i = 0; i < classifier_count; i++) {
		fprintf(fp, "classifier %d\n", i);
        fprintf(fp, "feature type %d\n", wc[i].feature.type);
        fprintf(fp, "x %d\n", wc[i].feature.x);
        fprintf(fp, "y %d\n", wc[i].feature.y);
        fprintf(fp, "w %d\n", wc[i].feature.w);
        fprintf(fp, "h %d\n", wc[i].feature.h);
        fprintf(fp, "threshold %f\n", wc[i].threshold);
        fprintf(fp, "polarity %d\n", wc[i].polarity);
        fprintf(fp, "weight %f\n", wc[i].weight);
	}
	fclose(fp);
	chmod(filepath, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
	return 0;
}

int read_config(const char* config_path, std::vector<WeakClassifier>& wc) {
	int count = 0;
	FILE* fp = fopen(config_path, "r");
	if (fp == NULL) {
		cerr << "read_config: could not open file " << config_path << endl;
		return -1;
	}

	// Check if number of weak classifiers can be read
	if (fscanf(fp, "count %d\n", &count) != 1) {
		cerr << "read_config: could not find classifier count" << endl;
		fclose(fp);
		return -1;
	}

	wc.clear();
	wc.reserve(count);

	//Read each weak classifier's data
	for (int i = 0; i < count; i++) {
		int index = 0;
		if (fscanf(fp, "classifier %d\n", &index) != 1) {
			cerr << "read_config: could not find classifier index " << i << endl;
			fclose(fp);
			return -1;
		}

		WeakClassifier curr;
		int type, x, y, w, h, polarity;
		double threshold, weight;

		int result = fscanf(fp,
			"feature type %d\n"
			"x %d\n"
			"y %d\n"
			"w %d\n"
			"h %d\n"
			"threshold %lf\n"
			"polarity %d\n"
			"weight %lf\n",
			&type, &x, &y, &w, &h, &threshold, &polarity, &weight);

		if (result != 8) {
			cerr << "read_config: could not parse classifier " << i << endl;
			fclose(fp);
			return -1;
		}

		curr.feature.type = type;
		curr.feature.x = x;
		curr.feature.y = y;
		curr.feature.w = w;
		curr.feature.h = h;
		curr.threshold = threshold;
		curr.polarity = polarity;
		curr.weight = weight;
		wc.push_back(curr);
	}	
	fclose(fp);
	return 0;
}
