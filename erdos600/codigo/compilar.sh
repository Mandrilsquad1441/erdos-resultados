#!/bin/zsh
# compilar.sh NAUTY_DIR -- builds the three geng variants (geng.c of nauty 2.8.9, unchanged, with the
# documented PRUNE hook) and the other programs.  NAUTY_DIR must be a configured and built nauty 2.8.9.
NA=$1; O="$NA/gtoolsW.o $NA/nautyW1.o $NA/nautilW1.o $NA/naugraphW1.o $NA/schreier.o $NA/naurng.o"
F="-O3 -march=native -DMAXN=WORDSIZE -DWORDSIZE=32 -I$NA"
cc ${=F} -DPRUNE=b3prune -DBOOKR=3 -DNOFINAL -o geng_b3nf $NA/geng.c b3prune.c ${=O}   # method 1, class "t <= 2"
cc ${=F} -DPRUNE=b2full -o geng_b2full $NA/geng.c b2full.c ${=O}                      # method 2, class "t <= 2"
cc ${=F} -DPRUNE=b3prune -DBOOKR=3 -o geng_b3 $NA/geng.c b3prune.c ${=O}              # direct, "1 <= t <= 2"
cc ${=F} -DPRUNE=b3prune -DBOOKR=4 -o geng_b4 $NA/geng.c b3prune.c ${=O}              # calibration r = 4
cc -O3 -march=native -o ext600 ext600.c ; cc -O3 -o brute600 brute600.c
