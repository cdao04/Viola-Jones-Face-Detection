#!/bin/bash
# Generate a list of image files in a directory and save to input.txt
# Usage: ./make-input-list.sh [directory] [outputfile]
# Default directory is current, default output is input.txt

DIR="${1:-.}"
OUTFILE="${2:-input.txt}"

shopt -s nullglob
IMAGES=( "$DIR"/*.{png,jpg,jpeg,bmp} )
COUNT=${#IMAGES[@]}

echo "$COUNT" > "$OUTFILE"
for img in "${IMAGES[@]}"; do
    basename "$img" >> "$OUTFILE"
done
shopt -u nullglob