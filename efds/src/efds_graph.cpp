#include "efds_graph.h"
using namespace std;

efds_graph::efds_graph(const vector<Sample>& samples,
                       char *config_dir_in,
                       char *accept_file_in,
                       char *reject_file_in,
                       int n_in) {
    n           = n_in;
    config_dir  = config_dir_in;
    accept_file = accept_file_in;
    reject_file = reject_file_in;

    /*
        Actor layout:
        actors[0]           : iis_source
        actors[1..n]        : classifiers
        actors[n+1]         : accept iis_sink
        actors[n+2..2n+1]   : reject iis_sinks (one per classifier)

        Fifo layout:
        fifos[0]            : iis_source -> classifier_0
        fifos[2*i + 1]      : classifier_i abort -> reject_sink_i
        fifos[2*i + 2]      : classifier_i continue -> classifier_i+1
        fifos[2*n]          : classifier_n-1 continue -> accept_sink
    */

    int total_actors = 1 + n + 1 + n;
    int total_fifos  = 1 + (2 * n);

    actors.reserve(total_actors);
    fifos.reserve(total_fifos);
    descriptors.reserve(total_actors);

    // Create fifos
    for (int j = 0; j < total_fifos; j++) {
        fifos.push_back((welt_c_fifo_pointer)welt_c_fifo_new(
            BUFFER_CAPACITY, sizeof(IIS*), j));
    }

    // iis_source
    actors.push_back(new iis_source(fifos[0], samples, 0));
    descriptors.push_back((char*)"actor iis_source");

    // Classifiers
    for (int i = 0; i < n; i++) {
        char *config_path = new char[256];
        snprintf(config_path, 256,
                "%s/stage_%d.cfg", config_dir, i);

        welt_c_fifo_pointer input_fifo    = fifos[2 * i];
        welt_c_fifo_pointer abort_fifo    = fifos[2 * i + 1];
        welt_c_fifo_pointer continue_fifo = fifos[2 * i + 2];

        actors.push_back(new classifier(input_fifo, continue_fifo,
                abort_fifo, config_path));
        descriptors.push_back((char*)"actor classifier");
    }

	// Accept sink
	char *accept_path = new char[256];
	snprintf(accept_path, 256, "%s", accept_file);
	actors.push_back(new iis_sink(fifos[2 * n], accept_path, n + 1));
	descriptors.push_back((char*)"actor iis_sink accept");

    // Reject sinks - one per classifier
    for (int i = 0; i < n; i++) {
        char *reject_path = new char[256];
        snprintf(reject_path, 256,
                "%s_stage_%d.txt", reject_file, i);
        actors.push_back(new iis_sink(fifos[2 * i + 1], reject_path, n + 2 + i));
        descriptors.push_back((char*)"actor iis_sink reject");
    }

    actor_count = (int)actors.size();
    fifo_count  = (int)fifos.size();
}

void efds_graph::scheduler() {
	int progress = 0;
	do {
		progress = 0;
		for (int i = 0; i < (int)actors.size(); i++) {
			if (actors[i]->enable()) {
				cout << "actor " << descriptors[i] << " enabled" << endl;
				actors[i]->invoke();
				cout << "actor " << descriptors[i] << " invoked" << endl;
				progress = 1;
			}
		}
	} while (progress);
}

efds_graph::~efds_graph() {
	cout << "delete efds_graph" << endl;
	for (int i = 0; i < (int)actors.size(); i++) {
		delete actors[i];
		actors[i] = nullptr;
	}
	actors.clear();
	for (int j = 0; j < (int)fifos.size(); j++) {
		welt_c_fifo_free(fifos[j]);
		fifos[j] = nullptr;
	}
	fifos.clear();
}
