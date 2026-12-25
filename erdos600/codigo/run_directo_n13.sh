#!/bin/zsh
# direct check at n = 13 without the reduction: no admissible graph with >= 40 edges.
# -d2 and -D10 are justified by lemma 3 (i) and (iii).  About 30 min in one thread.
time ./geng_b3 -d2 -D10 13 40:78 > directo_n13_ge40.g6
wc -l < directo_n13_ge40.g6
