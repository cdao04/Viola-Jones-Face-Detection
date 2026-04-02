#ifndef DATASET_SOURCE_H
#define DATASET_SOURCE_H

#include <fstream>
#include <vector>

extern "C" {
#include "welt_c_fifo.h"
#include "welt_c_util.h"
}

#include "welt_cpp_actor.h"
#include "welt_cpp_graph.h"
#include "iis_token.h"

#define DATASET_SOURCE_MODE_PROCESS 		1
#define DATASET_SOURCE_MODE_COMPLETE 		2
#define DATASET_SOURCE_MODE_ERROR 			3

class dataset_source : public welt_cpp_actor {
public:
    dataset_source(welt_c_fifo_pointer out_fifo, char *list_file_name, int index);
    ~dataset_source() override;

    bool enable() override;
    void invoke() override;
    void reset() override;
    void connect(welt_cpp_graph *graph) override;

private:
    welt_c_fifo_pointer out;
    char *file_name;

    ifstream inStream;
    char current_image_file[512];

    iis_token data;
    int next_index;

    vector<vector<int>>* read_txt_image_file(const char *name);
};

#endif


