This directory contains the C++ source for the EFDS training module.
The training module runs on the enee408m server and produces classifier 
configuration files consumed by the EFDS at runtime.

training_driver.cpp
    Entry point for the training pipeline. Loads face and non-face
    samples, builds the Haar feature pool, runs train_cascade(), and
    writes configuration files to the config/ output directory.
    Key parameters (M, max_stages, target detection/FP rates) are set
    directly in this file

adaboost.h / adaboost.cpp
    Implements the AdaBoost boosting algorithm. Each round selects the
    weak classifier (Haar feature + threshold + polarity) with the
    lowest weighted classification error, computes its alpha weight, and
    updates the sample weight distribution. Returns a StrongClassifier
    containing a list of WeakClassifiers and their alpha weights.

classifier_cascade.h / classifier_cascade.cpp
    Builds and evaluates the cascade of strong classifiers. Calls
    AdaBoost iteratively to train each cascade stage, then evaluates
    detection rate and false positive rate on validation data to decide
    whether to add more weak classifiers to the stage or move on to the
    next stage. Also provides evaluate_cascade() for inference.

feature_gen.h / feature_gen.cpp
    Generates the pool of Haar-like features and evaluates them using
    integral images. Supports five feature types:
      Type 0: 2-rectangle horizontal  (left - right)
      Type 1: 2-rectangle vertical    (top - bottom)
      Type 2: 3-rectangle horizontal  (left + right - center)
      Type 3: 3-rectangle vertical    (top + bottom - center)
      Type 4: 4-rectangle diagonal    (TL + BR - TR - BL)
    feature_pool() generates all valid feature placements over a 24x24
    window. evaluate_feature() uses the integral image for O(1) evaluation.

data_selection.h / data_selection.cpp
    Loads and preprocesses labeled 24x24 grayscale image samples from
    the MIT CBCL dataset. Images must first be converted to the
    comma-separated text format using enee408mim2txt. load_data() reads
    face and non-face directories and returns a combined Sample vector
    with labels (1 = face, 0 = non-face).

config.h / config.cpp
    Writes and reads classifier parameters to/from plaintext config
    files. write_config() serializes a StrongClassifier (list of weak
    classifiers with feature geometry, threshold, polarity, and weight)
    to a file. read_config() deserializes these files for use by the
    EFDS classifier actor in its configure mode.
    File naming convention: stage_<index>.cfg; cascade summary: cascade.cfg.

inference_driver.cpp
    Standalone inference binary used for testing a trained cascade on a
    single image text file (without the full Welter EFDS graph). Takes
    a config directory and an image text file as arguments. Used by the
    run_example_config.sh script.

config/
    Default output directory for configuration files produced by
    training_driver. Contains cascade.cfg and one stage_<n>.cfg per
    trained cascade stage.



The training module is built as part of the top-level CMake project:

  ./scripts/build.sh native

The training_driver binary is installed to $UXTMP after a successful build.



From this directory after building:

  ./training_driver

Face and non-face dataset paths and cascade parameters (M, max_stages,
target_detection_rate, max_false_positive_rate) are configured at the
top of training_driver.cpp. Output config files are written to config/.
