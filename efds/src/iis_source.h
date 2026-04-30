#ifndef iis_source_h
#define iis_source_h


/* Actor that acts as a file source, will read image samples into IIS objects */

#include <iostream>
#include <vector>
#include <cstring>
#include "welt_cpp_actor.h"
#include "welt_cpp_graph.h"
#include "efds_types.h"
#include "../../training/src/data_selection.h"
extern "C" {
#include "welt_c_fifo.h"
#include "welt_c_util.h"
}

#define IIS_SOURCE_PROCESS  (1)
#define IIS_SOURCE_COMPLETE (2)
#define IIS_SOURCE_ERROR    (3)

class iis_source : public welt_cpp_actor {
public:
	iis_source(welt_c_fifo_pointer out,
		const std::vector<Sample>& samples,
		int index);

	~iis_source() override;
	bool enable() override;
	void invoke() override;
	void reset() override;
	void connect(welt_cpp_graph *graph) override;
private:
	welt_c_fifo_pointer out;
	const std::vector<Sample>& samples;
	int sample_pos; //Position in samples vector
	int current_index; //IIS index k
};

#endif
