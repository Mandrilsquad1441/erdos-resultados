#!/bin/sh
# Reproduce all tables (one thread; about 15 minutes in total on a laptop).
cc -O3 -o gfsets2 gfsets2.c && cc -O2 -o check_b3 check_b3.c || exit 1
rm -f gf_out.txt gf_log.txt
for spec in "11 1 S" "11 1 B" "13 1 S" "13 1 B" "2 4 S" "2 4 B" "17 1 S" "17 1 B" "19 1 S" "19 1 B" \
            "23 1 S" "23 1 B" "5 2 S" "5 2 B" "3 3 S" "3 3 B" "29 1 S" "29 1 B" "31 1 S" "31 1 B" "2 5 B"; do
  ./gfsets2 $spec 12 32 >> gf_out.txt 2>> gf_log.txt
done
for spec in "2 5 S" "37 1 S" "37 1 B" "41 1 S" "41 1 B" "43 1 S" "43 1 B" "47 1 S" "47 1 B" "7 2 S" "7 2 B"; do
  ./gfsets2 $spec 29 48 >> gf_out.txt 2>> gf_log.txt
done
mkdir -p out && python3 mktable.py 12 48 out gf_out.txt
python3 check_b3.py out/testigos.txt && ./check_b3 out/testigos.txt
