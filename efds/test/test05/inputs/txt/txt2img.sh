#!/bin/bash
for img in *.txt; do
    if [ -f "$img" ]; then
        enee408mtxt2im "$img"
    fi
done
mv *.png ../png/
echo "Done converting face images"

