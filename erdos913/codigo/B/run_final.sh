#!/bin/sh
# run_final.sh -- FINAL computation of C(10^k), k <= 18, for Erdos #913 / A359747 (B913 lane).
# 2 threads, estimated ~6-8 min wall on an unloaded 2-core slice of this Apple M6
# (measured 1/100-sample estimate: ~760-800 s single-thread search), peak RSS ~0.5 GB,
# output files ~280 MB (list) + ~310 MB (omega file).
# Usage: sh run_final.sh            (X = 10^18)
#        sh run_final.sh 1e17       (other X)
set -e
cd "$(dirname "$0")"
X=${1:-1e18}
mkdir -p final
cc -O3 -march=native -Wall -Wextra -o b913 b913.c -lm -lpthread
shasum -a 256 b913.c nt64.h > final/source_sha256_$X.txt
# main run: prints C(10^k), last solution <= 10^k and the omega(n(n+1)) split for every k
/usr/bin/time -l ./b913 $X 2 final/list_$X.txt -omegafile final/omega_$X.txt \
    > final/run_$X.log 2> final/run_$X.err
cat final/run_$X.log
# SHA-256 of the list (one n per line, increasing, newline after each line)
shasum -a 256 final/list_$X.txt | tee final/list_$X.sha256
# independent re-tabulation of the decade table from the omega file (must equal the C table)
python3 summarize.py final/omega_$X.txt > final/summary_$X.txt
cat final/summary_$X.txt
# cheap post-checks (single thread, ~1-2 min each):
#  - 100000 random listed solutions re-verified from the definition by the Python factorizer
python3 pycheck.py verifysample final/list_$X.txt 100000 1 | tee final/postcheck_sample_$X.txt
#  - every listed solution <= 10^13 re-verified, with omega
python3 pycheck.py omega final/omega_$X.txt 10000000000000 | tee final/postcheck_omega_1e13_$X.txt
