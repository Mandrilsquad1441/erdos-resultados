#!/bin/zsh
# method 1 at n = 13: H = G - z (z of minimum degree d) from geng with the incremental prune, extension in Python
rm -f m1_n13.txt m1_n13.log
for d in 2 3 4 5 6 7; do
  /usr/bin/time -p ./geng_b3nf -q -d$((d-1)) 12 $((37-d)):66 2>>m1_n13.time | python3 -I ext600.py $d 37 >> m1_n13.txt 2>>m1_n13.log
done
echo done >> m1_n13.log
