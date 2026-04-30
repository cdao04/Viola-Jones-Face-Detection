#include "iis_source.h"
using namespace std;

iis_source::iis_source(welt_c_fifo_pointer out_in,
	const vector<Sample>& samples_in,
	int index) 
	: samples(samples_in) {  //Initialize in initializer list instead of storing copy

	mode = IIS_SOURCE_PROCESS;
	out = out_in;
	sample_pos = 0;
	current_index = 1;

	this->actor_set_index(index);

	if (samples.empty()) {
	cerr << "iis_source: no samples provided" << endl;
	mode = IIS_SOURCE_ERROR;
    }
}

bool iis_source::enable() {
	switch (mode) {
		case IIS_SOURCE_PROCESS:
			return welt_c_fifo_population(out) < welt_c_fifo_capacity(out);
		case IIS_SOURCE_COMPLETE:
        	return false;
		case IIS_SOURCE_ERROR:
			return false;
		default:
			return false;
    }
}

void iis_source::invoke() {
	switch (mode) {
		case IIS_SOURCE_PROCESS: {
            if (sample_pos >= (int)samples.size()) {
                mode = IIS_SOURCE_COMPLETE;
                break;
            }

            const Sample& sample = samples[sample_pos];

			// Allocate pixel data and copy from sample
            unsigned char* data = new unsigned char[IMG_PIXELS];
            memcpy(data, sample.pixels, IMG_PIXELS);

            // Create subwindow/IIS token
            image_subwindow *subwindow = new image_subwindow(IMG_WIDTH, IMG_HEIGHT, data);
            IIS *iis = new IIS(subwindow, current_index);
	
			// Write to output fifo
            welt_c_fifo_write(out, &iis);

            sample_pos++;
            current_index++;

            break;
		}

		case IIS_SOURCE_COMPLETE:
			break;
		case IIS_SOURCE_ERROR: 
			break;
		default:
			mode = IIS_SOURCE_ERROR;
			break;
	}
}

iis_source::~iis_source() {
}

void iis_source::reset() {
	mode = IIS_SOURCE_PROCESS;
	sample_pos = 0;
	current_index = 1;
}

void iis_source::connect(welt_cpp_graph *graph) {
    int port_index;
    int direction;

    direction = GRAPH_OUT_CONN_DIRECTION;
    port_index = 0;
    graph->add_connection(this, port_index, direction);
}
