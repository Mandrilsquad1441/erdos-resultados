#!/bin/zsh
# k=4 chain; attempt a: previous witness + pad; attempts b,c: previous witness with random flips + pad
cd "$(dirname "$0")"; mkdir -p chain k5   # needs fsk4 (fsk_search.c with -DK=4) here
N=$1; prev=$2; seed=$3; NMAX=$4; T=${5:-300}
att=0
while [ $N -le $NMAX ]; do
  seed=$((seed+1)); pad=$(( seed % 4 == 3 ? 1 : 0 )); att=$((att+1))
  tag=w$N.s$seed
  init=$prev
  if [ $((att % 3)) != 1 ]; then nf=$(( 4 + (seed % 3) * 4 )); python3 -I perturb.py $prev chain/init_$tag.txt $nf $seed; init=chain/init_$tag.txt; else nf=0; fi
  ./fsk4 $N $init chain/$tag.txt $seed $T 3 $pad 150 20 > chain/$tag.out 2> chain/$tag.log
  if [ "$(head -1 chain/$tag.out)" = "0" ]; then
    cp chain/$tag.txt chain/w$N.txt
    echo "N=$N ok seed=$seed pad=$pad perturb=$nf from=$prev $(tail -1 chain/$tag.log)" >> chain/progress.txt
    prev=chain/w$N.txt; N=$((N+1)); att=0
  else
    echo "N=$N fail seed=$seed pad=$pad perturb=$nf best=$(grep -o 'best=[0-9]*' chain/$tag.log | tail -1)" >> chain/progress.txt
  fi
done
