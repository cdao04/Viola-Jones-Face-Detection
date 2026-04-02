#ifndef RESULT_SINK_H
#define RESULT_SINK_H

#include <fstream>

extern "C" {
#include "welt_c_fifo.h"
#include "welt_c_util.h"
}

#include "welt_cpp_actor.h"
#include "welt_cpp_graph.h"
#include "iis_token.h"

#define RESULT_SINK_MODE_PROCESS 		1
#define RESULT_SINK_MODE_INACTIVE 		2
#define RESULT_SINK_MODE_ERROR 			3

class result_sink : public welt_cpp_actor {
public:
    result_sink(welt_c_fifo_pointer in_fifo, char *out_file_name, int index);
    ~result_sink() override;

    bool enable() override;
    void invoke() override;
    void reset() override;
    void connect(welt_cpp_graph *graph) override;

private:
    welt_c_fifo_pointer in;
    char *file_name;

    ofstream outStream;
};

#endif


