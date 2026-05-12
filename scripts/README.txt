This directory contains Bash scripts for building the project, preparing
sample sets, running the EFDS, and evaluating detection results.

build.sh
    Builds the full project (training module + EFDS) for either native
    compilation or Raspberry Pi cross-compilation.

    Usage (from top-level project directory):
      ./scripts/build.sh native    # build on enee408m server
      ./scripts/build.sh raspi     # cross-compile for Raspberry Pi

build-test-sets.sh
    Builds mixed labelled sample sets from the testing partition of the
    project dataset (project-dataset/testing/). Used by the EFDS to
    measure detection rate and false positive rate. Each output set
    contains a txt/ subdirectory of 24x24 grayscale image text files
    and a ground_truth.txt mapping each sample index to F (face) or
    NF (non-face).

    Output: dataset/test-sets/
      test_tiny/    10   total — sanity check
      test_small/   50   total — quick run
      test_medium/  200  total — meaningful metrics
      test_large/   500  total — balanced large
      test_full/    1394 total — entire testing partition

    Usage (from top-level project directory):
      ./scripts/build-test-sets.sh

build-training-sets.sh
    Builds single-class sample sets from the project dataset for use by
    the training module. Training samples come from the training
    partition; held-out evaluation samples (used for cascade threshold
    tuning) come from the testing partition. All sets preserve the
    natural ~1:2 face:non-face ratio of the source data.

    Output: dataset/training-sets/
      face-small/     (200)   nonface-small/    (400)
      face-medium/    (600)   nonface-medium/   (1200)
      face-full/      (1944)  nonface-full/     (3639)
      face-eval/      (485)   nonface-eval/     (909)

    Usage (from top-level project directory):
      ./scripts/build-training-sets.sh

evaluate.sh
    Compares an EFDS results file against a ground truth file and prints
    detection rate, false positive rate, and overall accuracy.

    Usage:
      ./scripts/evaluate.sh <results.txt> <ground_truth.txt>

    Both files use the format: <index> <F|NF>

run_example_config.sh
    Converts a single input image to the 24x24 grayscale text format
    using enee408mim2txt, optionally builds the inference_driver binary,
    and runs the cascade defined in training/src/config.

    Usage (from top-level project directory):
      ./scripts/run_example_config.sh --image <path/to/image.png>

    Options:
      --image      <path>   Path to input image (required)
      --config-dir <path>   Directory containing cascade.cfg and
                            config_*.txt (default: training/src/config)
      --binary     <path>   Path to inference_driver binary
                            (default: training/src/inference_driver)
      --skip-build          Skip compilation; use an existing binary

deploy_pi.sh
    Deploys the cross-compiled EFDS binary to the Raspberry Pi.

runme_pi.sh
    Runs the EFDS detect binary on the Raspberry Pi for performance
    measurement.

All scripts are run from the top-level project directory unless
otherwise noted. All scripting in this project is done in Bash. The
sample-set builders (build-test-sets.sh and build-training-sets.sh)
require the enee408mim2txt utility, which is only available on the
enee408m server.
