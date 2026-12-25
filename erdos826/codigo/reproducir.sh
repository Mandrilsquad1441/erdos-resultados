#!/bin/sh
# Erdos #826: every command behind the submitted numbers (each run is single-threaded).
set -e
cc -O3 -march=native -o tau_census tau_census.c -lm
cc -O3 -march=native -o fam_census fam_census.c -lm
python3 -I maxtau.py 2000000004096            # D(2e12+4096) = 7680 at 1927522396800 (Lemma 1)
# Program A: the five chunks (about 2.3 h of CPU for one thread in total)
./tau_census 1 100000000000              > A_1_100000000000.txt
./tau_census 100000000001 250000000000   > A_100000000001_250000000000.txt
./tau_census 250000000001 500000000000   > A_250000000001_500000000000.txt
./tau_census 500000000001 750000000000   > A_500000000001_750000000000.txt
./tau_census 750000000001 1000000000000  > A_750000000001_1000000000000.txt
CH="A_1_100000000000.txt A_100000000001_250000000000.txt A_250000000001_500000000000.txt A_500000000001_750000000000.txt A_750000000001_1000000000000.txt"
python3 -I juntar.py . $CH                   # writes A3_hasta_1e12.txt; N_3, j-table, SHA-256
# comparison with backlands420's public files (download them yourself from the two repositories)
python3 -I cmp_backlands.py c3_survivors_1e11.txt bl3_census_by_k.tsv bl2_census_by_k.tsv $CH
# Program B against A on 6 fixed and 8 random windows (random.seed(826), see datos/ventanas)
for w in "1 10000000000" "100000000001 101000000000" "250000000001 251000000000" "500000000001 501000000000" \
         "750000000001 751000000000" "999000000001 1000000000000" \
         "244000000001 245000000000" "293000000001 294000000000" "356000000001 357000000000" "463000000001 464000000000" \
         "589000000001 590000000000" "666000000001 667000000000" "753000000001 754000000000" "904000000001 905000000000"; do
  set -- $w
  ./fam_census $1 $2 > B_$1_$2.txt; ./tau_census $1 $2 > Aw_$1_$2.txt
  python3 -I cmp826.py Aw_$1_$2.txt B_$1_$2.txt
done
# Programs B and C certify every listed element (tau(n+k) <= 3k for k <= 2560)
./fam_census -list < A3_hasta_1e12.txt | tail -1
python3 -I check3.py A3_hasta_1e12.txt
seq 1 3000 > todos_hasta_3000.txt; python3 -I check3.py todos_hasta_3000.txt   # accepts exactly 41 = N_3(3000)
