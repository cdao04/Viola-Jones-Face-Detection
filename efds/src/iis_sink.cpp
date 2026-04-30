#include "iis_sink.h"
using namespace std;

iis_sink::iis_sink(welt_c_fifo_pointer in_in, char *filename_in, int index) {
    mode     = IIS_SINK_PROCESS;
    in       = in_in;
    filename = filename_in;

    this->actor_set_index(index);

    file = fopen(filename, "w");
    if (file == NULL) {
        cerr << "iis_sink: could not open file " << filename << endl;
        mode = IIS_SINK_ERROR;
    }
}

bool iis_sink::enable() {
    switch (mode) {
        case IIS_SINK_PROCESS:
            return welt_c_fifo_population(in) >= 1;
        case IIS_SINK_ERROR:
            return false;
        default:
            return false;
    }
}

void iis_sink::invoke() {
    switch (mode) {
        case IIS_SINK_PROCESS: {
            IIS *iis = NULL;
            welt_c_fifo_read(in, &iis);
            if (iis == NULL) {
                cerr << "iis_sink: received null IIS token" << endl;
                mode = IIS_SINK_ERROR;
                break;
            }

            if (fprintf(file, "%d\n", iis->index) < 0) {
                cerr << "iis_sink: file write failed" << endl;
                mode = IIS_SINK_ERROR;
                break;
            }
	/*		
			printf("SEGFAULT CHECK !! 2\n");
            // free IIS token
            delete[] iis->subwindow->data;
            delete iis->subwindow;
            delete iis;
*/
            mode = IIS_SINK_PROCESS;
            break;
        }
        case IIS_SINK_ERROR:
            mode = IIS_SINK_ERROR;
            break;
        default:
            mode = IIS_SINK_ERROR;
            break;
    }
}

iis_sink::~iis_sink() {
    if (file != NULL) {
        fclose(file);
        file = NULL;
    }
	delete[] filename;
}

void iis_sink::reset() {
    mode = IIS_SINK_PROCESS;
}

void iis_sink::connect(welt_cpp_graph *graph) {
    int port_index;
    int direction;

    direction = GRAPH_IN_CONN_DIRECTION;
    port_index = 0;
    graph->add_connection(this, port_index, direction);
}
