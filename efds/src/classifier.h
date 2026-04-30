#ifndef classifier_h
#define classifier_h
/*
Description
*/

#include "welt_cpp_actor.h"
#include "welt_cpp_graph.h"
#include "weak_classifier.h"

#include <vector>
#include <cstring>
#include "classifier_cascade.h"
#include "config.h"
#include "efds_types.h"
//other includes...
extern "C" {
#include "welt_c_fifo.h"
#include "welt_c_util.h"
}

/*
Actor Modes
*/

#define CLASSIFIER_CONFIGURE	(1)
#define CLASSIFIER_READ			(2)
#define CLASSIFIER_CLASSIFY		(3)
#define CLASSIFIER_TRUE			(4)
#define CLASSIFIER_FALSE		(5)

class classifier : public welt_cpp_actor {
public:
	classifier(
		welt_c_fifo_pointer input_in,
		welt_c_fifo_pointer continue_in,
		welt_c_fifo_pointer abort_in,
		char *filset);

	~classifier() override;
	bool enable() override;
	void invoke() override;
	void reset() override;
	void connect(welt_cpp_graph *graph) override;

private:
	welt_c_fifo_pointer c_input;
	welt_c_fifo_pointer c_continue;
	welt_c_fifo_pointer c_abort;
	char *fileset;
	std::vector<WeakClassifier> weak_classifiers;
	double decision_threshold;
	IIS *current_iis;
};
#endif
