#!/bin/sh
# w423 alone, started from the holes below 64, stages [K, 2K-16), up to TARGET; then compared with the list
TARGET=$1; LIST=$2
awk '$1<64' $LIST > wpre.txt; K=64
while [ $K -lt $TARGET ]; do HI=$((2*K-16)); [ $HI -gt $TARGET ] && HI=$TARGET; nice -n 10 ./w423 wpre.txt $K $K $HI 2>/dev/null >> wpre.txt || exit 1; K=$HI; done
awk -v t=$TARGET '$1<t' $LIST | cmp - wpre.txt && echo "PREFIX below $TARGET EQUAL: $(wc -l < wpre.txt) holes"
