#include "classifier.h"

classifier::classifier(
        welt_c_fifo_pointer c_input_in,
        welt_c_fifo_pointer c_continue_in,
        welt_c_fifo_pointer c_abort_in,
		char *fileset_in) {

		mode = CLASSIFIER_CONFIGURE;
		c_input = c_input_in;
		c_continue = c_continue_in;
		c_abort = c_abort_in;
		fileset = fileset_in;
}

bool classifier::enable() {
	bool result = false;
	switch (mode) {
		case CLASSIFIER_CONFIGURE:
			result = true;
			break;
		case CLASSIFIER_READ:
			result = welt_c_fifo_population(c_input) >= 1;
			break;
		case CLASSIFIER_CLASSIFY:
			result = true;
			break;
		case CLASSIFIER_TRUE:
			result = welt_c_fifo_population(c_continue) < welt_c_fifo_capacity(c_continue);
			break;
		case CLASSIFIER_FALSE:
			result = welt_c_fifo_population(c_abort) < welt_c_fifo_capacity(c_abort);
			break;
		default:
			result = false;
			break;
	}
	return result;
}

void classifier::invoke() {
	switch (mode) {
		case CLASSIFIER_CONFIGURE: {
			if (read_config(fileset, weak_classifiers) != 0) {
				cerr << "classifier: cannot read config file" << endl;
				mode = CLASSIFIER_FALSE;
				break;
			}

			decision_threshold = 0.0;
			for (const auto& wc : weak_classifiers) {
				decision_threshold += wc.weight;
			}
			decision_threshold *= 0.5;
			mode = CLASSIFIER_READ;
			break;
		}

		case CLASSIFIER_READ: {
			welt_c_fifo_read(c_input, &current_iis);
			mode = CLASSIFIER_CLASSIFY;
			break;
		}

		case CLASSIFIER_CLASSIFY: {
			Sample sample;
			sample.label = 0;
			memcpy(sample.pixels, current_iis->subwindow->data, IMG_PIXELS);

			// Compute weighted sum
			double weighted_sum = 0.0;
			for (const auto& wc : weak_classifiers) {
				int h = weak_classify_sample(wc, sample);
				weighted_sum += wc.weight * h;
			}	

			// Decide where to move
			if (weighted_sum >= decision_threshold) {	
				printf("%f >= %f, Classifier decision: this is a face\n", weighted_sum, decision_threshold);
				mode = CLASSIFIER_TRUE;
			} else {
				printf("%f < %f, Classifier decision: this is not a face\n", weighted_sum, decision_threshold);
				mode = CLASSIFIER_FALSE;
			}
			break;
		}

		case CLASSIFIER_TRUE: {
			welt_c_fifo_write(c_continue, &current_iis);
			mode = CLASSIFIER_READ;
			break;
		}

		case CLASSIFIER_FALSE: {
			welt_c_fifo_write(c_abort, &current_iis);
			mode = CLASSIFIER_READ;
			break;
		}	

		default: {
			mode = CLASSIFIER_CONFIGURE;
			mode = CLASSIFIER_READ;
			break;
		}		
	}
}

classifier::~classifier() {
	delete[] fileset;
}

void classifier::reset() {
    mode = CLASSIFIER_CONFIGURE;
    current_iis = nullptr;
    weak_classifiers.clear();
    decision_threshold = 0.0;
}

void classifier::connect(welt_cpp_graph *graph) {
	int port_index;
	int direction;

	direction = GRAPH_IN_CONN_DIRECTION;
	port_index = 0;
	graph->add_connection(this, port_index, direction);

	direction = GRAPH_OUT_CONN_DIRECTION;
	port_index = 1;
	graph->add_connection(this, port_index, direction);

	direction = GRAPH_OUT_CONN_DIRECTION;
    port_index = 2;
    graph->add_connection(this, port_index, direction);

}
