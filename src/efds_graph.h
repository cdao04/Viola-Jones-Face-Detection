#ifndef efds_graph_h
#define efds_graph_h

extern "C" {
#include "welt_c_fifo.h"
}
#include "welt_c_actor.h"
//What other welter libraries shoule we include?

#include "efds_types.h"
#include "dataset_source.h"
#include "result_sink.h"
//#include any other files we write

//Define global vars here (buffer capacity, etc)

//Define actor enumeration here (may not be necessary if we only have 1 type) 

class efds_graph : public welt_cpp_graph{
public:
	efds_graph(char *out_file, int n); //n = # of classifiers
	~efds_graph();
private:
	int n;
	int fifo_count;

	void scheduler() override;
};

#endif

