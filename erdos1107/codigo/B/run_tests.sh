#!/bin/bash
# run_tests.sh -- small validation suite for verifyB (single thread, each step < 3 min, < 1 GB).
# Usage: bash run_tests.sh > logs/run_tests.log 2>&1
set -u
cd "$(dirname "$0")"
mkdir -p logs
N="nice -n 10"
say() { echo; echo "=== $* ==="; }
cc -O3 -march=native -Wall -Wextra -o verifyB verifyB.c -lpthread -lm || exit 1
cc -O3 -march=native -Wall -o bruteB bruteB.c || exit 1

say "1. literal brute force (trial division + coin-change DP), n <= 10^7"
for r in 3 4; do $N ./bruteB $r 10000001 logs/brute_r${r}_1e7.bin; done

say "2. verifyB min-summand dump for n <= 10^7 vs brute force (bit kernel and byte kernel)"
for r in 3 4; do for k in --bitseg --byteseg; do
  $N ./verifyB -r $r -M 2^24 -X 1e8 -t 1 --nomain $k --dump 10000001 logs/dump_r${r}${k}.bin > logs/dump_r${r}${k}.log 2>&1
  if cmp -s logs/dump_r${r}${k}.bin logs/brute_r${r}_1e7.bin; then echo "r=$r $k: dump IDENTICAL to brute force on [0, 10^7]"; else echo "r=$r $k: DUMP MISMATCH"; fi
done; done

say "3. Python literal brute force, n < 2*10^5"
for r in 3 4; do $N python3 brute.py $r 200000 logs/dump_r${r}--bitseg.bin; done

say "4. r=3 complete run M=2^28, X=10^10 (exceptions below M, counts, T check, main check, spot reps)"
$N ./verifyB -r 3 -M 2^28 -X 1e10 -t 1 --tcheck 20000 --spot 3000 --exc logs/exc_r3_M2e28.txt --reps logs/reps_r3_M2e28.txt --fails logs/fails_r3_M2e28.txt
$N python3 checkreps.py logs/reps_r3_M2e28.txt
$N python3 checkreps.py logs/fails_r3_M2e28.txt 3

say "5. r=4 complete run M=2^28, X=10^10"
$N ./verifyB -r 4 -M 2^28 -X 1e10 -t 1 --tcheck 4000 --spot 3000 --exc logs/exc_r4_M2e28.txt --reps logs/reps_r4_M2e28.txt --fails logs/fails_r4_M2e28.txt
$N python3 checkreps.py logs/reps_r4_M2e28.txt
$N python3 checkreps.py logs/fails_r4_M2e28.txt 4

say "6. work partition test: 1, 3, 7 work units run serially must give identical T and identical results"
for r in 3 4; do for t in 1 3 7; do
  echo "r=$r units=$t: $($N ./verifyB -r $r -M 2^26 -X 3e9 -t $t --serial --sieve 10 --blk 2^16 --fails logs/part_r${r}_t${t}.txt --exc logs/part_exc_r${r}_t${t}.txt 2>&1 | grep -E 'checksum|quick pass' | sed 's/.*checksum/checksum/; s/.*quick-fails/quick-fails/' | tr '\n' ' ')"
done; md5 -q logs/part_r${r}_t*.txt logs/part_exc_r${r}_t*.txt | sort | uniq -c; done

say "7. negative control: M below the largest exception; every true exception in [M, 10^7] must be reported UNRESOLVED"
$N ./verifyB -r 3 -M 1024 -X 1e7 -t 1 --segw 128 --blk 512 --sieve 10 --fails logs/negctl_r3.txt | grep -E "EXCEPTIONS|thorough pass|MAIN RESULT"
$N ./verifyB -r 4 -M 2^17 -X 1e7 -t 1 --segw 2^12 --blk 2^14 --sieve 10 --fails logs/negctl_r4.txt | grep -E "EXCEPTIONS|thorough pass|MAIN RESULT"
python3 - <<'PY'
for r, f, M in [(3, 'logs/negctl_r3.txt', 1024), (4, 'logs/negctl_r4.txt', 131072)]:
    d = open('logs/brute_r%d_1e7.bin' % r, 'rb').read()
    unres = set(int(l.split()[0]) for l in open(f) if 'UNRESOLVED' in l)
    true_exc = set(n for n in range(M, len(d)) if d[n] > r + 1)
    print("r=%d: %d true exceptions in [M, 10^7], all reported UNRESOLVED: %s; plus %d representable n the bounded fallback could not certify at this tiny M (reported, not assumed)"
          % (r, len(true_exc), true_exc <= unres, len(unres - true_exc)))
PY
for r in 3 4; do grep stage logs/negctl_r$r.txt > logs/negctl_r${r}_resolved.txt; $N python3 checkreps.py logs/negctl_r${r}_resolved.txt $r; done
echo; echo "run_tests.sh finished"
