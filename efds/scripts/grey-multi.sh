#!/bin/bash
# Batch convert all images in a directory to txt using enee408mim2txt <filename> grayscale
# Usage: ./grey-multi.sh [directory]
# If no directory is given, uses current directory

DIR="${1:-.}"

shopt -s nullglob
for img in "$DIR"/*.{png,jpg,jpeg,bmp}; do
    base=$(basename "$img")

    echo "Converting $base..."
    enee408mim2txt "$base" grayscale
done
shopt -u nullglob