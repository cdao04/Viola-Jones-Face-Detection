#!/bin/bash
# Compare a results.txt (index F|NF) to a ground_truth.txt (same format).

if [ $# -ne 2 ]; then
    echo "Usage: $0 <results.txt> <ground_truth.txt>"
    exit 1
fi

awk '
    NR==FNR { gt[$1] = $2; next }
    {
        idx = $1; pred = $2
        if (gt[idx] == "F"  && pred == "F")  tp++
        if (gt[idx] == "NF" && pred == "NF") tn++
        if (gt[idx] == "F"  && pred == "NF") fn++
        if (gt[idx] == "NF" && pred == "F")  fp++
    }
    END {
        total = tp + tn + fp + fn
        if (total == 0) { print "No matched samples"; exit 1 }
        printf "Total:           %d\n", total
        printf "Correct:         %d (%.2f%%)\n", tp+tn, 100*(tp+tn)/total
        printf "True positives:  %d\n", tp
        printf "True negatives:  %d\n", tn
        printf "False positives: %d\n", fp
        printf "False negatives: %d\n", fn
        if (tp+fn > 0) printf "Detection rate:  %.2f%%\n", 100*tp/(tp+fn)
        if (fp+tn > 0) printf "False pos rate:  %.2f%%\n", 100*fp/(fp+tn)
    }
' "$2" "$1"
