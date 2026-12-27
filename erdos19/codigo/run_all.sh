#!/bin/zsh
# usage: ./run_all.sh LO HI   (run from the directory that contains efl_cyc; writes certs/cN.txt.gz and appends to census.log)
mkdir -p certs
for n in $(seq $1 $2); do
  s=$(date +%s)
  nice -n 15 ./efl_cyc $n certs/c$n.txt.gz >> census.log 2>> census.err
  e=$(date +%s); echo "n=$n time=$((e-s))s" >> census_time.log
done
