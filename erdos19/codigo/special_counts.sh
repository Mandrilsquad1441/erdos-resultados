#!/bin/zsh
# Per n: classes in the certificates; classes made only of subgroup cosets and 2-lines (no full orbit of size >= 3);
# and the two trivial classes (single line Z_n; all 2-lines = K_n) when present.
cd "${EFL_DIR:-.}"   # directory that contains certs/
for n in $(seq $1 $2); do
  gzip -dc certs/c$n.txt.gz | cut -d';' -f2 | awk -v n=$n '{ tot++; onlysub=1; all2=1; for(i=1;i<=NF;i++){ m=split($i,a,","); s=($i ~ /s$/); if(m>=3 && !s) onlysub=0; if(m!=2) all2=0 } if(onlysub) os++; if(all2) k2++; if(NF==1 && $1 ~ /s$/ && split($1,b,",")==n) one++ } END { printf "n=%d classes=%d only_subgroups_and_2lines=%d Kn=%d single_line=%d\n", n, tot, os, k2, one }'
done
