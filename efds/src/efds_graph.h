#ifndef efds_graph_h
#define efds_graph_h

#include <iostream>
#include <vector>
extern "C" {
#include "welt_c_fifo.h"
#include "welt_c_util.h"
}
#include "welt_cpp_graph.h"
#include "welt_cpp_actor.h"
#include "efds_types.h"
#include "iis_source.h"
#include "iis_sink.h"
#include "classifier.h"
#include "../../training/src/data_selection.h"

#define BUFFER_CAPACITY (1024)

class efds_graph : public welt_cpp_graph{
public:
    efds_graph(const std::vector<Sample>& samples,
               char *config_dir,
               char *accept_file,
               char *reject_file,
               int n);
    ~efds_graph();

    void scheduler() override;

private:
    int n;
    char *config_dir;
    char *accept_file;
    char *reject_file;
};

#endif
