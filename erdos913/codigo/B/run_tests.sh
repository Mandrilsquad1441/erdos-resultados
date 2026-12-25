#!/bin/sh
# run_tests.sh -- validation suite for b913 (each step single-threaded, < ~2 minutes,
# < 1 GB RAM).  Usage: sh run_tests.sh [quick]
# Output: logs/tests_<date>.log ; exits non-zero on the first failure.
set -e
cd "$(dirname "$0")"
mkdir -p logs lists
LOG=logs/tests_$(date +%Y%m%d_%H%M%S).log
exec > "$LOG" 2>&1
N="nice -n 10"
echo "== build"
cc -O3 -march=native -Wall -Wextra -o b913 b913.c -lm -lpthread
cc -O3 -march=native -o brute1 brute1.c
cc -O3 -march=native -o brute2 brute2.c -lm
shasum -a 256 b913.c nt64.h brute1.c brute2.c pycheck.py summarize.py

echo "== (1) literal brute force (SPF sieve) vs b913, n <= 10^6"
$N ./brute1 1000000 > lists/t_brute1_1e6.txt
$N ./b913 1e6 1 lists/t_b913_1e6.txt -q > /dev/null
cmp lists/t_brute1_1e6.txt lists/t_b913_1e6.txt && echo "PASS list n<=1e6 identical ($(wc -l < lists/t_b913_1e6.txt) solutions)"

echo "== (1b) segmented brute force vs b913, n <= 10^9"
$N ./brute2 1000000000 > lists/t_brute2_1e9.txt
$N ./b913 1e12 1 lists/t_b913_1e12.txt > logs/t_b913_1e12.out
awk '$1<=1000000000' lists/t_b913_1e12.txt | cmp - lists/t_brute2_1e9.txt && echo "PASS list n<=1e9 identical"

echo "== (2) known values up to 10^12"
cat logs/t_b913_1e12.out
for kv in "10^1) = 5 " "10^2) = 13 " "10^3) = 32 " "10^4) = 66 " "10^5) = 140 " "10^6) = 299 " "10^7) = 662 " \
          "10^8) = 1469 " "10^9) = 3358 " "10^10) = 7864 " "10^11) = 19074 " "10^12) = 46992  last=999760216968 "; do
  grep -q "C($kv" logs/t_b913_1e12.out && echo "PASS C($kv" || { echo "FAIL C($kv"; exit 1; }
done
head -22 lists/t_b913_1e12.txt | tr '\n' ',' ; echo
[ "$(head -22 lists/t_b913_1e12.txt | tr '\n' ',')" = "1,3,4,7,8,16,24,27,31,48,63,71,72,107,108,124,127,199,242,243,256,400," ] && echo "PASS first 22 terms"

echo "== (4) negative / positive controls"
for n in 288 9800; do if grep -qx "$n" lists/t_b913_1e12.txt; then echo "FAIL $n listed"; exit 1; else echo "PASS $n rejected"; fi; done
[ "$(grep -cx 8 lists/t_b913_1e12.txt)" = "1" ] && echo "PASS 8 counted once"
python3 pycheck.py neg 8 288 9800

[ "$1" = "quick" ] && { echo "quick mode: done"; exit 0; }

echo "== (3) python: every solution <= 10^13 re-verified (own factorization), omega too"
$N ./b913 1e13 1 lists/t_b913_1e13.txt -omegafile lists/t_b913_1e13_omega.txt -q > /dev/null
$N python3 pycheck.py verify lists/t_b913_1e13.txt 10000000000000
$N python3 pycheck.py omega lists/t_b913_1e13_omega.txt 10000000000000

echo "== (5) python: independent completeness via ALL powerful numbers, n <= 10^10"
$N python3 pycheck.py complete 10000000000 lists/t_b913_1e12.txt

echo "== (6) internal cross-checks at 10^14 (scalar path / no square split / other B / allpow enumeration)"
$N ./b913 1e14 1 lists/t_def_1e14.txt -q | grep "^# time"
$N ./b913 1e14 1 lists/t_sc_1e14.txt -scalar -nosq -B 1000 -q | grep "^# b913"
$N ./b913 1e14 1 lists/t_ap_1e14.txt -allpow -q | grep "^# b913"
cmp lists/t_def_1e14.txt lists/t_sc_1e14.txt && cmp lists/t_def_1e14.txt lists/t_ap_1e14.txt && echo "PASS 1e14 lists identical across 3 code paths"
shasum -a 256 lists/t_def_1e14.txt
echo "ALL TESTS PASSED"
