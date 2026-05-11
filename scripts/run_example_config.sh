#!/usr/bin/env bash
# run_example_config.sh
#
# Convert a PNG/image to the 24x24 grayscale text format expected by the
# training inference driver, build the driver if needed, and run the cascade
# defined in training/src/config (cascade.cfg + config_<n>.txt files).
#
# Usage:
#   ./scripts/run_example_config.sh --image <path/to/image.png> [OPTIONS]
# Options:
#   --image      <path>   Path to input image (required)
#   --config-dir <path>   Directory containing cascade.cfg and config_*.txt
#                         (default: training/src/config)
#   --binary     <path>   Path to an existing inference_driver binary
#                         (default: training/src/inference_driver)
#   --skip-build          Skip compilation and run the existing binary

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"
SRC_DIR="$REPO_ROOT/training/src"
CONFIG_DIR="$SRC_DIR/config"
BINARY="$SRC_DIR/inference_driver"
IMAGE=""
SKIP_BUILD=0

while [[ $# -gt 0 ]]; do
    case "$1" in
        --image)
            IMAGE="$2"; shift 2 ;;
        --config-dir)
            CONFIG_DIR="$2"; shift 2 ;;
        --binary)
            BINARY="$2"; shift 2 ;;
        --skip-build)
            SKIP_BUILD=1; shift ;;
        *)
            echo "ERROR: unknown option: $1" >&2
            exit 1 ;;
    esac
done

if [[ -z "$IMAGE" ]]; then
    echo "ERROR: --image is required" >&2
    echo "Usage: $0 --image <path/to/image.png> [--config-dir <dir>] [--binary <path>] [--skip-build]" >&2
    exit 1
fi

if [[ ! -f "$IMAGE" ]]; then
    echo "ERROR: image not found: $IMAGE" >&2
    exit 1
fi

if [[ ! -f "$CONFIG_DIR/cascade.cfg" ]]; then
    echo "ERROR: cascade.cfg not found under $CONFIG_DIR" >&2
    exit 1
fi

if ! command -v enee408mim2txt >/dev/null 2>&1; then
    echo "ERROR: enee408mim2txt not found in PATH." >&2
    echo "       This script must be run on the enee408m server." >&2
    exit 1
fi

TMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TMP_DIR"' EXIT

TMP_PNG="$TMP_DIR/input.png"
TMP_TXT="$TMP_DIR/input.txt"

cp "$IMAGE" "$TMP_PNG"
( cd "$TMP_DIR" && enee408mim2txt input.png grayscale > /dev/null )

if [[ ! -f "$TMP_TXT" ]]; then
    echo "ERROR: enee408mim2txt did not produce input.txt in $TMP_DIR" >&2
    exit 1
fi

if [[ "$SKIP_BUILD" -eq 0 ]]; then
    echo "Building inference driver..."
    g++ -std=c++17 -O2 \
        -o "$BINARY" \
        "$SRC_DIR/inference_driver.cpp" \
        "$SRC_DIR/classifier_cascade.cpp" \
        "$SRC_DIR/adaboost.cpp" \
        "$SRC_DIR/config.cpp" \
        "$SRC_DIR/feature_gen.cpp"
    echo "Build complete: $BINARY"
fi

if [[ ! -f "$BINARY" ]]; then
    echo "ERROR: binary not found: $BINARY" >&2
    exit 1
fi

echo "Using config dir: $CONFIG_DIR"
echo "Using binary:     $BINARY"
echo "Input text file:  $TMP_TXT"
echo ""

"$BINARY" "$CONFIG_DIR" "$TMP_TXT"
