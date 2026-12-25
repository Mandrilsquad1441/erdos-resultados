#!/bin/zsh
# restarts.sh K N s T R seed [init]: up to R restarts of symtabu with timeout T; stop at first success; log to restarts.log
K=$1; N=$2; S=$3; T=$4; R=$5; seed=$6; init=${7:--}
for i in $(seq 1 $R); do
  seed=$((seed+1))
  r=$(timeout $T ./symtabu $N $K $S $seed 100000000000 $init 2>/dev/null | grep SOLVED)
  if [[ -n "$r" ]]; then echo "$(date +%T) try=$i $r" >> restarts.log; mkdir -p wit; echo "${r##*: }" > wit/k${K}_N${N}_s${S}.txt; exit 0; fi
done
echo "$(date +%T) K=$K N=$N s=$S: no solution in $R x ${T}s" >> restarts.log
