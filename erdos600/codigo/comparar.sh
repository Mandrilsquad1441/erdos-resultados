#!/bin/zsh
# comparar.sh NAUTY_DIR -- canonical forms (nauty labelg) of the graphs found by both methods, by edge count
NA=$1
for M in m1 m2; do for e in 37 38 39; do
  awk -v e=$e '$1==e' ${M}_n13.txt | python3 -I el2g6.py 13 | $NA/labelg -q 2>/dev/null | sort -u > ${M}_n13_e$e.can
done; done
for e in 37 38 39; do echo "e=$e: $(wc -l < m1_n13_e$e.can) / $(wc -l < m2_n13_e$e.can)"; cmp m1_n13_e$e.can m2_n13_e$e.can && echo "  identical"; done
