#!/bin/zsh
# usage: chain3.sh r hmax [geng-binary] [TAG]
# m_h(r) = least e(H) over good graphs H on 2r+h vertices (see prune714.c).
# For h>=1 every good H with e edges has max degree <= e - m_{h-1}(r).
# Each e below m_h is excluded by an exhaustive run with that full degree bound;
# at e = m_h a witness is first sought with max degree <= 3 (cheaper), and the
# full-degree run is done only if that finds nothing.
r=$1; hmax=$2; G=${3:-./geng714A}; TAG=${4:-A}
D3=${D3:-3}
run() { # N e D outfile -> prints count and time
  local o; o=$(R714=$r $G $1 $2:$2 -D$3 $4 2>&1)
  if echo "$o" | grep -q impossible; then : > $4; echo "0 0"; return; fi
  local t=$(echo "$o" | sed -n 's/.* in \([0-9.]*\) sec.*/\1/p')
  echo "$(wc -l < $4 | tr -d ' ') ${t:-?}"
}
prev=-1
for h in $(seq 0 $hmax); do
  N=$((2*r+h))
  if [ $prev -lt 0 ]; then L=0; else L=$(( (N*prev + N-3)/(N-2) )); fi
  e=$L; [ $e -gt 0 ] && e=$((e-1))
  while true; do
    if [ $prev -lt 0 ]; then D=$e; else D=$((e-prev)); [ $D -lt 0 ] && D=0; fi
    f=../data/${TAG}_r${r}_h${h}_e${e}
    if [ $D -gt $D3 ]; then
      set -- $(run $N $e $D3 $f.D$D3.g6)
      echo "r=$r h=$h N=$N e=$e D<=$D3 (witness search) good=$1 time=$2s"
      if [ "$1" != "0" ]; then mode="witness(D<=$D3)"; break; fi
    fi
    set -- $(run $N $e $D $f.D$D.g6)
    echo "r=$r h=$h N=$N e=$e D<=$D (full) good=$1 time=$2s"
    if [ "$1" != "0" ]; then mode="full(D<=$D)"; break; fi
    e=$((e+1))
  done
  echo "RESULT r=$r h=$h N=$N m=$e ex=$(( N*(N-1)/2 - e )) averaging_bound=$L found_by=$mode"
  prev=$e
done
