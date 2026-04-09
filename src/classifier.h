#ifndef CLASSIFIER_H
#define CLASSIFIER_H

#include <iostream>
#include <vector>
#include <string>

extern "C" {
#include "welt_c_fifo.h"
}

#include "welt_cpp_actor.h"
#include "iis_token.h"

/* ----------- ACTOR MODES --------------- */
#define CLASSIFIER_MODE_CONFIGURE		0
#define CLASSIFIER_MODE_READ			1
#define CLASSIFIER_MODE_CLASSIFY		2
#define CLASSIFIER_MODE_TRUE			3
#define CLASSIFIER_MORE_FALSE			4

/* DEFINE HARR FEATURES HERE */


/* Classifier only has 3 ports: 1 input (I) and 2 output (A and C) */
#define MAX_PORTS		3

class classifier : public welt_cpp_actor {
public:
	classifier(welt_c_fifo_pointer input_fifo, welt_c_fifo_pointer continue_fifo,
			   welt_c_fifo_pointer abort_fifo, string config_file_name, int index);
		
	bool enable() override;
	void invoke() override;
	void reset() override;
	~classifier() override;
	void connect_graph(welt_cpp_graph *graph);

private:
	welt_c_fifo_pointer input_fifo;
	welt_c_fifo_pointer continue_fifo;
	welt_c_fifo_pointer abort_fifo;

	

}



#endif
