#!/bin/bash
# Build single-class training sample sets from the project dataset.
# Each output directory contains only face or only non-face samples in
# the per-image .txt format expected by the training module.
#
# Output: ~/enee408m/team6/dataset/training-sets/
#
#   Training partition (used to fit weak classifiers via AdaBoost):
#     face-small/      200  faces       nonface-small/   400  non-faces
#     face-medium/     600  faces       nonface-medium/  1200 non-faces
#     face-full/       1944 faces       nonface-full/    3639 non-faces
#
#   Evaluation partition (for threshold tuning and final metrics):
#     face-eval/       485  faces       nonface-eval/    909  non-faces

set -e

TRAIN_DATASET="${HOME}/enee408m/team6/training/data/project-dataset/training"
EVAL_DATASET="${HOME}/enee408m/team6/training/data/project-dataset/testing"
OUTPUT_BASE="${HOME}/enee408m/team6/dataset/training-sets"

if ! command -v enee408mim2txt >/dev/null 2>&1; then
    echo "ERROR: enee408mim2txt not found in PATH (run on the enee408m server)" >&2
    exit 1
fi

convert_class() {
    local outname="$1" src_dir="$2" requested="$3"
    local outdir="$OUTPUT_BASE/$outname"

    if [ ! -d "$src_dir" ]; then
        echo "ERROR: source directory not found: $src_dir" >&2
        exit 1
    fi

    local n_available
    n_available=$(find "$src_dir" -maxdepth 1 -name "*.png" | wc -l)

    local count="$requested"
    if [ "$count" -eq 0 ] || [ "$count" -gt "$n_available" ]; then
        count="$n_available"
    fi

    echo ""
    echo "=== Building $outname ($count samples) ==="

    rm -rf "$outdir"
    mkdir -p "$outdir"

    local i src base
    for i in $(seq 1 "$count"); do
        src="$(printf '%s/%04d.png' "$src_dir" "$i")"
        [ -f "$src" ] || { echo "  skip missing: $src" >&2; continue; }

        base="$(basename "$src")"
        cp "$src" "$outdir/$base"
        ( cd "$outdir" && enee408mim2txt "$base" grayscale >/dev/null )
        rm "$outdir/$base"
    done

    echo "  Done: $outdir"
}

mkdir -p "$OUTPUT_BASE"

echo "Training source: $TRAIN_DATASET"
echo "Eval source:     $EVAL_DATASET"
echo "Output:          $OUTPUT_BASE"

# Format: NAME  FACE_COUNT  NONFACE_COUNT   (0 = use all available)
PRESETS=(
    "small   200    400"
    "medium  600   1200"
    "full      0      0"
)

for spec in "${PRESETS[@]}"; do
    read -r name n_face n_nonface <<< "$spec"
    convert_class "face-$name"    "$TRAIN_DATASET/face"     "$n_face"
    convert_class "nonface-$name" "$TRAIN_DATASET/non-face" "$n_nonface"
done

convert_class "face-eval"    "$EVAL_DATASET/face"      0
convert_class "nonface-eval" "$EVAL_DATASET/non-face"  0

echo ""
echo "All training sets built under: $OUTPUT_BASE"
