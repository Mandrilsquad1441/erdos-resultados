#!/bin/sh
# cross-check of the circulant table with the group-orbit program gs64 (no vertex-transitivity shortcut)
for spec in 20:11 21:10 22:10 23:11 24:11 25:12 26:12 27:12 28:12 29:13 30:13 31:14 32:14 33:14 34:15 35:14 36:15 37:16 38:16 39:16 40:16 41:16 42:16 43:18 44:18 45:18 46:18 47:18 48:18 49:19 50:20 51:20 52:20; do
  n=${spec%:*}; c=${spec#*:}
  python3 -I grp2.py Z$n 1 > g_x.txt
  a=$(./gs64 g_x.txt $((c+1)) 0 | tail -1 | sed 's/.*found=//')
  b=$(./gs64 g_x.txt $c 0 | tail -1 | sed 's/.*found=//')
  echo "n=$n c=$c: circulants with alpha_tri<=$c: $a ; with alpha_tri<=$((c-1)): $b"
done
