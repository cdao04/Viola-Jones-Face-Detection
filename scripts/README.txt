This directory contains Bash scripts for building the project, running
the EFDS on test sets, and evaluating detection results.

build.sh
    Builds the full project (training module + EFDS) for either native
    compilation or Raspberry Pi cross-compilation.

    Usage (from top-level project directory):
      ./scripts/build.sh native    # build on enee408m server
      ./scripts/build.sh raspi     # cross-compile for Raspberry Pi

build-test-sets.sh
    Converts testing dataset images to the 24x24 grayscale text format
    and assembles them into labelled test sets of various sizes under
    test-sets/. Must be run on the enee408m server where
    enee408mim2txt is available.

    Usage (from top-level project directory):
      ./scripts/build-test-sets.sh

evaluate.sh
    Compares an EFDS results file against a ground truth file and prints
    detection rate, false positive rate, and accuracy statistics.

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
                            config_*.txt files (default: training/src/config)
      --binary     <path>   Path to inference_driver binary
                            (default: training/src/inference_driver)

deploy_pi.sh
    Deploys the cross-compiled EFDS binary to the Raspberry Pi.

runme_pi.sh
    Runs the EFDS detect binary on the Raspberry Pi for performance
    measurement.

All scripts must be run from the top-level project directory unless
otherwise stated. All scripting in this project is done in Bash.

