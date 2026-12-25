#!/bin/zsh
# k=5 chain from Akbaba's public k5_w1513 witness
cd "$(dirname "$0")"; mkdir -p chain k5   # needs fsk4/fsk5 (fsk_search.c with -DK=4/5) here
N=$1; prev=$2; seed=$3; NMAX=$4; T=${5:-900}
while [ $N -le $NMAX ]; do
  seed=$((seed+1)); pad=$(( seed % 2 ))
  tag=k5w$N.s$seed
  ./fsk5 $N $prev k5/$tag.txt $seed $T 3 $pad 150 20 > k5/$tag.out 2> k5/$tag.log
  if [ "$(head -1 k5/$tag.out)" = "0" ]; then
    cp k5/$tag.txt k5/k5_w$N.txt
    echo "N=$N ok seed=$seed pad=$pad $(tail -1 k5/$tag.log)" >> k5/progress.txt
    prev=k5/k5_w$N.txt; N=$((N+1))
  else
    echo "N=$N fail seed=$seed pad=$pad best=$(grep -o 'best=[0-9]*' k5/$tag.log | tail -1)" >> k5/progress.txt
  fi
done
