#!/bin/zsh
# usage: ./run_k.sh k solveA_output [bits]   -> writes table lines to stdout
# For every line of program A's output: M=T+1; tail_check.py gives m* (and, with "bits", a Python
# big-integer recomputation and a gap-free m); full (program B) re-checks directly for m = m*, m*+1, ...
k=$1; f=$2; bits=$3
while read line; do
  D=${${line%% *}#D=}; Ds=${D//,/ }
  T=${${line##* T=}%% *}; mA=${${line##* m=}%% *}
  M=$((T+1))
  out=$(python3 -I tail_check.py $k "$Ds" $M $bits) || { echo "TAILFAIL $D"; continue; }
  ms=${${out##* mstar=}%% *}
  m=$ms
  while true; do
    o2=$(./full $k $M $m ${=Ds}); if [[ $o2 == *verdict=OK* ]]; then break; fi
    m=$((m+1)); if (( m > ms+8 )); then o2="FULLFAIL"; break; fi
  done
  okA=$(( mA >= ms ))
  echo "$out | B: m=$m ${o2##* S_m=} | A: m=$mA T=$T mA>=mstar:$okA"
done < $f
