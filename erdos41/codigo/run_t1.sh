#!/bin/sh
# Table 1: X=2, c = j/100 for j = 125..103.   usage: sh run_t1.sh census1 out1   (the folder out1 must exist)
# c = 1.03 takes about 16 min with census1 and about 45 min with census2; c = 1.04 about 7 and 15 min; the rest is seconds.
prog=$1; out=$2
for j in 125 124 123 122 121 120 119 118 117 116 115 114 113 112 111 110 109 108 107 106 105 104 103; do
  ./$prog $j 100 2 > $out/c${j}_X2.txt
done
