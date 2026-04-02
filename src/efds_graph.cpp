#include "efds_graph.h"

efds_graph::efds_graph(char *out_file_in, int n_in) {
	out_file = out_file_in;
	n_in = n;

	//# of fifos should be double the number of actors
	fifo_count = 2 * n;
	actors.reserve(n);
	fifos.reserve(fifo_count);

	//declare a bunch of fifos
	//todo double check implementation (this was pasted from lab 6)
    for(int j = 1; j <= fifo_count; j++){
    fifos[j] = welt_c_fifo_new(BUFFER_CAPACITY, 12, j);
    }
	
	//declare all actors
	//assuming the name of actor is "efds_classifier"
	actors[0] = (new efds_classifier(
		fifos[0],	//input port I
		fifos[1],	//output port A
		fifos[2]	//output port C
		));
	for (int i = 1; i < n; i++) {
		actors[i] = (new efds_classifier(
			fifos[2*i],		//input port I
			fifos[2*i + 1],	//output port A
			fifos[2*i + 2]	//output port C
			));
	}
}

//Scheduler
efds_graph::schedule() {
	int progress = 0;
	int images_processed = 0;

	do {
		if (actors[0]->enable()) {
            printf("actor 0 is enabled\n");
        	actors[0]->invoke();
            printf("actor 0 is invoked\n");
        	progress=true;
        } else {
        	progress=false;
        }
		
		for (int i = 1; i < n; i++) {
			if (actors[i]->enable()) {
				printf("actor %d is enabled\n", i);	
				actors[i]->invoke();
				printf("actor %d is invoked\n", i);		
		}
		//todo print result to file
		printf("%d %s\n", i, actors[i]->result);
	} while (progress);
	/* Terminate FIFO*/
    /*
    for (int j = 1; j<=fifo_count; j++){
        welt_c_fifo_free(fifos[j]);
    }

    int i;
    for (i=0; i<actor_count; i++) {
        delete actors[i];
    }
   */
}

//Destructor
edfs_graph::~edfs_graph(){};
