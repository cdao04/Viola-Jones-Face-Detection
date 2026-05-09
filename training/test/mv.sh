#!/bin/bash
count=0
for f in ../nonface-txt-eval/*.txt; do
    base=$(basename "$f" .txt)
    num=$((10#$base))  # convert to base 10 integer
    if (( num % 2 != 0 )); then
        cp "$f" ../../../efds/test/test05/inputs/txt/
        count=$((count + 1))
        if (( count >= 25 )); then
            break
        fi
    fi
done

