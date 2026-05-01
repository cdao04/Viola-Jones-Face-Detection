#!/usr/bin/env bash
#
# Expected layout in the current directory (set up by deploy_pi.sh):
#
#   ./detect                 cross-compiled EFDS executable
#   ./inputs/                directory of *.txt sub-window files (STIF format)
#   ./config/                cascade.cfg + stage_<i>.cfg files
#   ./results/               output directory (created here if missing)
#
# Configurable via environment variables:
#
#   NUM_STAGES   number of cascade stages to use (default: derived from
#                the number of stage_*.cfg files in ./config)
#   ACCEPT_FILE  path to write accepted-image listing (default:
#                ./results/accepted.txt)
#   REJECT_BASE  prefix for per-stage rejection files; the EFDS appends
#                "_stage_<i>.txt" (default: ./results/rejected)

set -e

if [ ! -x ./detect ]; then
    >&2 echo "runme error: ./detect not found or not executable"
    exit 1
fi

if [ ! -d ./inputs ]; then
    >&2 echo "runme error: ./inputs directory not found"
    exit 1
fi

if [ ! -d ./config ]; then
    >&2 echo "runme error: ./config directory not found"
    exit 1
fi

mkdir -p ./results

if [ -z "$NUM_STAGES" ]; then
    NUM_STAGES=$(find ./config -maxdepth 1 -type f -name 'stage_*.cfg' | wc -l)
fi

if [ "$NUM_STAGES" -lt 1 ]; then
    >&2 echo "runme error: could not determine cascade stage count"
    >&2 echo "             set NUM_STAGES explicitly or check ./config"
    exit 1
fi

ACCEPT_FILE="${ACCEPT_FILE:-./results/accepted.txt}"
REJECT_BASE="${REJECT_BASE:-./results/rejected}"

echo "runme: running EFDS on $(uname -m) with $NUM_STAGES stage(s)"
echo "runme: inputs=./inputs config=./config"

start_ns=$(date +%s%N)
./detect ./inputs ./config "$ACCEPT_FILE" "$REJECT_BASE" "$NUM_STAGES"
end_ns=$(date +%s%N)

elapsed_ms=$(( (end_ns - start_ns) / 1000000 ))
echo "runme: detect finished in ${elapsed_ms} ms"
echo "runme: results in ./results/"
