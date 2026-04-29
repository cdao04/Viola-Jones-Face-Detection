Viola-Jones Face Detection - Team 6 Project
Contributors: Christina Dao, Taegon Hibbitts, Parnika Murthy, Nuhad Samad

This contains the EFDS (Event-Driven Dataflow System) runtime for face detection.
The system executes a cascade of strong classifiers using an actor-based model.
Each classifier stage in the pipeline processes an indexed-image subwindows and passes the results.

Concept:
- IIS (Indexed Image Sub-window): token passed between actors containing an image pointer and index
- PTIS: pointer to an image subwindow
- Each classifier stage:
    - receives an IIS token
    - evaluates it using trained parameters
    - outputs to either:
        C (continue to next stage)
        A (reject)

Main files:
- efds_types.h: defines the token types for the actor
- weak_classifier.h/.cpp: applies the weak classifier decision rule
- efds_graph.h/.cpp: defines the graph structure and the actor connections


Input:
- Configuration files from training module
- Converted image data


Output:
- Classification results

