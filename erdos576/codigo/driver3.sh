#!/bin/zsh
# driver2.sh stream secs n1 n2 ... : for each n pick the best of three seeds
# (best/n, best/(n-1) + vertex, best/(n+1) - min-degree vertex), run q3vtx, keep the best.
Z=<scratch>/lanes/Z15
stream=$1; secs=$2; shift 2
cells=("$@")
mkdir -p $Z/runs/chain
cd $Z/runs
for n in $cells; do
  bin=$Z/code/q3vtx2; [ $n -gt 64 ] && bin=$Z/code/q3vtx2_big
  seedf=$Z/best/n${n}.txt
  if [ -f $seedf ]; then cur=$(head -1 $seedf | awk '{print $2}'); else cur=0; fi
  bestseed=$seedf; bestm=$cur
  p=$((n-1)); q=$((n+1))
  if [ -f $Z/best/n${p}.txt ]; then
    python3 -I $Z/code/addvertex.py $Z/best/n${p}.txt chain/up_${stream}_${n}.txt
    o=$($bin $n chain/up_${stream}_${n}.txt chain/upf_${stream} 0.001 1 0.3 0.1 2000000 0.002 1000 2>/dev/null); r=(${=o})
    if [ "${r[3]}" = "1" ] && [ "${r[2]}" -gt "$bestm" ]; then bestm=${r[2]}; bestseed=chain/upf_${stream}_n${n}_m${r[2]}.txt; fi
  fi
  if [ -f $Z/best/n${q}.txt ]; then
    python3 -I $Z/code/delvertex.py $Z/best/n${q}.txt chain/dn_${stream}_${n}.txt
    o=$($bin $n chain/dn_${stream}_${n}.txt chain/dnf_${stream} 0.001 1 0.3 0.1 2000000 0.002 1000 2>/dev/null); r=(${=o})
    if [ "${r[3]}" = "1" ] && [ "${r[2]}" -gt "$bestm" ]; then bestm=${r[2]}; bestseed=chain/dnf_${stream}_n${n}_m${r[2]}.txt; fi
  fi
  if [ ! -f $seedf ] || [ "$bestm" -gt "$cur" ]; then cp $bestseed $seedf; cur=$bestm; fi
  rng=$(( (RANDOM<<15) + RANDOM ))
  pre=f${stream}_${n}_${rng}
  out=$(nice -n 10 $bin $n $seedf $pre $secs $rng ${T0:-0.25} ${T1:-0.08} 2000000 0.002 200000 2> log_${pre}.txt)
  res=(${=out})
  got=${res[2]}; ok=${res[3]}
  echo "$(date +%H:%M:%S) n=$n chainseed=$bestm start=$cur got=$got ok=$ok rng=$rng" >> $Z/driver_${stream}.log
  if [ "$ok" = "1" ] && [ "$got" -gt "$cur" ]; then cp ${pre}_n${n}_m${got}.txt $Z/best/n${n}.txt; fi
done
