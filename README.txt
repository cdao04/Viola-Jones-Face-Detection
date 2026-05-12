ENEE 408M - Embedded Face Detection System (EFDS)
Team 6: Christina Dao, Taegon Hibbitts, Parnika Murthy, Nuhad Samad
University of Maryland, College Park, Spring 2026

This project implements a Viola-Jones based Embedded Face Detection
System (EFDS) in C++ using the Welter-C++ dataflow framework. The system
is structured as a cascade of strong classifiers, each implemented as a
dataflow actor. Input images are passed through the cascade as Indexed
Image Sub-window (IIS) tokens; images that pass all classifiers are
accepted as faces.

The project consists of two main components:

  training/   - Training module: runs on the enee408m server.
                Reads labeled image samples, generates a pool of
                Haar-like features, runs AdaBoost to select and weight
                weak classifiers, and writes classifier configuration
                files used by the EFDS.

  efds/       - EFDS runtime: designed to run on the Raspberry Pi
                (cross-compiled) or natively on enee408m for testing.
                Reads configuration files produced by the training module
                and classifies a list of input images.

DIRECTORY STRUCTURE:

  CMakeLists.txt          Top-level CMake build file
  README.txt              This file
  doc/
    dataset-partition.txt Listing of the dataset partitioning used
  efds/
    src/                  EFDS actor and graph source code
    test/                 EFDS test suite (run with dxtest)
    scripts/              Helper scripts for image conversion and input
  training/
    src/                  Training module source code
    test/                 Training module test suite (run with dxtest)
    data/                 Dataset directory (not submitted; see below)
  scripts/                Top-level automation and evaluation scripts
  dataset/	              Pre-built sample set directories for evaluation
	test-sets/			  Sample sets used for testing
	training-sets/		  Sample sets used for training	


All builds are performed from the top-level project directory

Native build (enee408m server):
  ./scripts/build.sh native

Raspberry Pi cross-compilation:
  ./scripts/build.sh raspi

The build script calls enee408m_proj_config followed by enee408m_makeme.
The resulting binaries are installed to $UXTMP.

The training driver binary is: training_driver
The EFDS detection binary is:  detect


The training module reads face and non-face images from the dataset and
writes classifier configuration files to a config/ directory.

  cd training/src
  ./training_driver

The training driver uses the MIT CBCL dataset located at:
  training/data/project-dataset/training/face-txt/
  training/data/project-dataset/training/non-face-txt/


The detect binary takes a cascade config directory and a list of input
image text files:

  detect <config_dir> <input_list.txt>

To build test-set image lists from the dataset testing images:
  ./scripts/build-test-sets.sh

To run the EFDS on a test set and evaluate accuracy:
  ./scripts/evaluate.sh <results.txt> <ground_truth.txt>

To run a single image through an existing cascade configuration:
  ./scripts/run_example_config.sh --image <path/to/image.png>


All tests use the dxtest framework and can be run from the top-level
directory. Individual test suites:

  EFDS tests:     cd efds/test && dxtest
  Training tests: cd training/test && dxtest

Each test directory contains a test-desc.txt describing the test and a
correct-output.txt used for output comparison.

The specific partitioning used in experiments is documented in:
  doc/dataset-partition.txt

The dataset is the MIT CBCL face dataset, located at:
  training/data/project-dataset/

>>>>>>> 436a8c99076ba38918fba3b688920d6f25be981a
