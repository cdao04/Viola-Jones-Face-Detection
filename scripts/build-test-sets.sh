#!/bin/bash
# Build mixed labelled test sets from the project dataset's testing partition.
# Used by the EFDS to measure detection rate and false positive rate.
#
# Output: ~/enee408m/team6/dataset/test-sets/
#   test_tiny/    10   total — sanity check
#   test_small/   50   total — quick run
#   test_medium/  200  total — meaningful metrics
#   test_large/   500  total — balanced large
#   test_full/    1394 total — entire test set
#
# Each set contains:
#   txt/              0001.txt ... NNNN.txt (24x24 grayscale text)
#   ground_truth.txt  one line per sample: "<idx> F" or "<idx> NF"

set -e

DATASET="${HOME}/enee408m/team6/training/data/project-dataset/testing"
OUTPUT_BASE="${HOME}/enee408m/team6/dataset/test-sets"
FACE_DIR="$DATASET/face"
NONFACE_DIR="$DATASET/non-face"

if ! command -v enee408mim2txt >/dev/null 2>&1; then
    echo "ERROR: enee408mim2txt not found in PATH (run on the enee408m server)" >&2
    exit 1
fi

if [ ! -d "$FACE_DIR" ] || [ ! -d "$NONFACE_DIR" ]; then
    echo "ERROR: dataset directory not found: $DATASET" >&2
    exit 1
fi

build_set() {
    local name="$1" n_face="$2" n_nonface="$3"
    local outdir="$OUTPUT_BASE/test_${name}"

    echo ""
    echo "=== Building test_${name} (${n_face} face + ${n_nonface} non-face) ==="

    rm -rf "$outdir"
    mkdir -p "$outdir/txt"
    : > "$outdir/ground_truth.txt"

    local idx=1 src_dir count label src dst_base
    for class in face nonface; do
        if [ "$class" = "face" ]; then
            src_dir="$FACE_DIR";    count="$n_face";    label="F"
        else
            src_dir="$NONFACE_DIR"; count="$n_nonface"; label="NF"
        fi

        for i in $(seq 1 "$count"); do
            src="$(printf '%s/%04d.png' "$src_dir" "$i")"
            [ -f "$src" ] || { echo "  skip missing: $src" >&2; continue; }

            dst_base="$(printf '%04d' "$idx")"
            cp "$src" "$outdir/txt/${dst_base}.png"
            ( cd "$outdir/txt" && enee408mim2txt "${dst_base}.png" grayscale >/dev/null )
            rm "$outdir/txt/${dst_base}.png"

            echo "${idx} ${label}" >> "$outdir/ground_truth.txt"
            idx=$((idx + 1))
        done
    done

    echo "  Done: $((idx - 1)) samples in $outdir"
}

mkdir -p "$OUTPUT_BASE"

build_set "tiny"    5    5      # 10   total — sanity check
build_set "small"   25   25     # 50   total — quick run
build_set "medium"  100  100    # 200  total — meaningful metrics
build_set "large"   250  250    # 500  total — balanced large
build_set "full"    485  909    # 1394 total — entire test set

echo ""
echo "All test sets built under: $OUTPUT_BASE"
