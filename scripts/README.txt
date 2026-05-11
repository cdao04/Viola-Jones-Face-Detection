Scripts for running the inference example using the cascade config

Purpose
-
This folder contains a small helper script to convert an image into the 24x24 grayscale text format expected by the training code, build a minimal inference driver, and run the cascade defined in `training/src/config` (for example `cascade.cfg` and the `config_<stage>.txt` files).

Prerequisites
-
- Python 3
- `g++` (or another C++17-capable compiler) available on PATH
- Python package: Pillow (install with `pip install Pillow`)

Quick run (recommended)
-
From the repository root, run:

```bash
python3 scripts/run_example_config.py --image test/test01/0002.png
```

The script will:
- convert the input image to a 24×24 grayscale text file (temporary)
- build the `inference_driver` binary from the sources in `training/src`
- run the driver using the cascade config files in `training/src/config`

Optional flags
-
- `--config-dir <path>` : point to a different directory containing `cascade.cfg` and `config_<n>.txt` files (defaults to `training/src/config`).
- `--binary <path>` : specify an existing compiled `inference_driver` binary to use instead of building.
- `--skip-build` : do not attempt to build; run an existing binary (use with `--binary`).

Build manually (if you prefer)
-
If you want to compile the driver yourself, the script compiles these sources. Example command (adjust paths as needed):

```bash
g++ -std=c++17 -O2 -o training/src/inference_driver \
	training/src/inference_driver.cpp \
	training/src/classifier_cascade.cpp \
	training/src/adaboost.cpp \
	training/src/config.cpp \
	training/src/feature_gen.cpp
```

How it works (short)
-
- `run_example_config.py` uses Pillow to load and resize any image to 24×24 grayscale, then writes a comma-separated text file where each line contains 24 pixel values.
- The script then compiles `inference_driver.cpp` (unless you pass `--skip-build`) which:
	- loads the cascade metadata from `cascade.cfg` and per-stage `config_<n>.txt` files using the existing `load_cascade()` implementation,
	- reads the 24×24 pixel text file, evaluates the cascade with `evaluate_cascade()` and prints a short result like `prediction 1` and `label FACE`.

Troubleshooting
-
- If the script fails with `RuntimeError: Driver build failed`, check that `g++` is installed and on your PATH.
- If you see an error `ModuleNotFoundError: No module named 'PIL'`, run `pip install Pillow`.
- If your environment is Windows and you prefer to use PowerShell, replace `python3` with `python` in the commands above.
