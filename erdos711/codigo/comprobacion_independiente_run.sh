#!/bin/zsh
cd <scratch>/chk711
L=80313433200; P=8; s=$(date +%s)
for n t in 27 62 28 65; do
  for i in $(seq 0 $((P-1))); do lo=$((L*i/P)); hi=$((L*(i+1)/P)); nice -n 8 ./m711 $n $t $lo $hi > out_${n}_${i}.txt & done
done
wait
echo "ALLDONE elapsed $(( $(date +%s)-s )) s"
for n in 27 28; do cat out_${n}_*.txt | grep DONE; cat out_${n}_*.txt | grep -c "^D"; done
