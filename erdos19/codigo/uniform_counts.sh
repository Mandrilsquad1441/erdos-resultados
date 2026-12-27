#!/bin/zsh
# For each n, count certificate structures in which every line has the same size k (k=3: cyclic STS; k=4: cyclic S(2,4,n); k=q+1 with n=q^2+q+1: cyclic projective planes)
cd "${EFL_DIR:-.}"   # directory that contains certs/
for n in $(seq $1 $2); do
  gzip -dc certs/c$n.txt.gz | cut -d';' -f2 | awk -v n=$n '{ k=-1; ok=1; for(i=1;i<=NF;i++){ m=split($i,a,","); if(k<0)k=m; else if(m!=k){ok=0;break} } if(ok) c[k]++ } END { for(k in c) if(k+0>2 && k+0<n+0) printf "n=%d uniform_k=%d count=%d\n", n, k, c[k] }'
done
