#!/bin/zsh
# method 2 at n = 13: H = G - z (z of minimum degree d) from geng with the full-check prune, extension in C
rm -f m2_n13.txt m2_n13.log
for d in 2 3 4 5 6 7; do
  /usr/bin/time -p ./geng_b2full -q -d$((d-1)) 12 $((37-d)):66 2>>m2_n13.time | ./ext600 $d 37 >> m2_n13.txt 2>>m2_n13.log
done
echo done >> m2_n13.log
