#ifndef iis_sink_h
#define iis_sink_h

/* Actor that acts as a file sink, will read info from IIS objects into files */


#include <iostream>
#include <stdio.h>
#include "welt_cpp_actor.h"
#include "welt_cpp_graph.h"
#include "efds_types.h"
extern "C" {
#include "welt_c_fifo.h"
#include "welt_c_util.h"
}

#define IIS_SINK_PROCESS    (1)
#define IIS_SINK_ERROR      (2)

class iis_sink : public welt_cpp_actor {
public:
    iis_sink(welt_c_fifo_pointer in, char *filename, int index);

    ~iis_sink() override;
    bool enable() override;
    void invoke() override;
    void reset() override;
    void connect(welt_cpp_graph *graph) override;

private:
    welt_c_fifo_pointer in;
    char *filename;
    FILE *file;
};

#endif
