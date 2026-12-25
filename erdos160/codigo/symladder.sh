#!/bin/zsh
# symladder.sh K s startfile outdir T attempts seed : extend symmetric solution N -> N+2 repeatedly
K=$1; S=$2; start=$3; out=$4; T=$5; A=$6; seed=$7
mkdir -p $out
w=$(cat $start | tr -d ' \n'); N=${#w}
while true; do
  N2=$((N+2)); ok=0
  half=${w[1,$(( (N+1)/2 ))]}
  for a in $(seq 1 $A); do
    seed=$((seed+1))
    echo "$((RANDOM % K))$half" > $out/init.txt
    res=$(timeout $T ./symtabu $N2 $K $S $seed 1000000000000 $out/init.txt 2>/dev/null | grep SOLVED)
    if [[ -n "$res" ]]; then w=${res##*: }; N=$N2; echo "$w" > $out/k${K}_N${N}.txt; echo "$(date +%T) N=$N solved a=$a" >> $out/log.txt; ok=1; break; fi
    echo "$(date +%T) N=$N2 fail a=$a" >> $out/log.txt
  done
  (( ok == 0 )) && { echo "stuck at $N" >> $out/log.txt; break; }
done
