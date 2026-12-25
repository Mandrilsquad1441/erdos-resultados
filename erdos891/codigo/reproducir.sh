#!/bin/sh
# Erdos #891: all commands behind the submitted numbers (single thread).
set -e
for f in dfs_omega sieve_omega kern_omega centres centres2; do cc -O3 -march=native -o $f $f.c -lm; done
# dense part: D1 (DFS), D2 (sieve), D3 (kernels)
for k in 2 3 4 5; do ./dfs_omega $k 1000000 > dfs_k${k}_Y1000000.txt; done
./dfs_omega 5 10000000 > dfs_k5_Y10000000.txt;  ./kern_omega 5 10000000 > kern_k5_Y10000000.txt;  ./sieve_omega 5 10000000 > sieve_k5_Y10000000.txt
./dfs_omega 6 100000000 > dfs_k6_Y100000000.txt; ./kern_omega 6 100000000 > kern_k6_Y100000000.txt; ./sieve_omega 6 100000000 > sieve_k6_Y100000000.txt
./dfs_omega 7 1000000000 > dfs_k7_Y1000000000.txt; ./kern_omega 7 1000000000 > kern_k7_Y1000000000.txt; ./sieve_omega 7 1000000000 > sieve_k7_Y1000000000.txt
./dfs_omega 8 10000000000 > dfs_k8_Y10000000000.txt; ./sieve_omega 8 10000000000 > sieve_k8_Y10000000000.txt
./dfs_omega 8 100000000000 > dfs_k8_Y100000000000.txt; ./kern_omega 8 100000000000 > kern_k8_Y100000000000.txt
./dfs_omega 9 50000000000 > dfs_k9_Y50000000000.txt; ./sieve_omega 9 50000000000 > sieve_k9_Y50000000000.txt
./dfs_omega 9 1000000000000 > dfs_k9_Y1000000000000.txt; ./kern_omega 9 1000000000000 > kern_k9_Y1000000000000.txt
./dfs_omega 10 2000000000000 > dfs_k10_Y2000000000000.txt; ./kern_omega 10 2000000000000 > kern_k10_Y2000000000000.txt
# sparse part: S1 and S2 for every centre R <= 10^30 + P_k, trial bound B = 2000
for k in 5 6 7 8 9 10; do
  RHI=$(python3 -I -c "import sys; ps=[2,3,5,7,11,13,17,19,23,29]; P=1
for p in ps[:int(sys.argv[1])]: P*=p
print(10**30+P)" $k)
  ./centres  $k 1 $RHI 2000 > S1_k${k}_1e30.txt
  ./centres2 $k 1 $RHI 2000 > S2_k${k}_1e30.txt
done
# checks
for k in 5 6 7 8 9 10; do python3 -I count_centres.py $k:$(grep SUMMARY S1_k${k}_1e30.txt | sed 's/.*Rhi=\([0-9]*\).*/\1/'); done
python3 -I fail_check.py 5 dfs_k5_Y10000000.txt S1_k5_1e30.txt
python3 -I fail_check.py 6 dfs_k6_Y100000000.txt S1_k6_1e30.txt
python3 -I fail_check.py 7 dfs_k7_Y1000000000.txt S1_k7_1e30.txt
python3 -I fail_check.py 8 dfs_k8_Y10000000000.txt S1_k8_1e30.txt
python3 -I fail_check.py 9 dfs_k9_Y50000000000.txt S1_k9_1e30.txt
python3 -I fail_check.py 10 dfs_k10_Y2000000000000.txt S1_k10_1e30.txt
for k in 5 6 7 8 9 10; do python3 -I bad_centres.py $k $(ls dfs_k${k}_Y*.txt | tail -1); done
python3 -I verify891.py dfs_k%d_Y1000000.txt dfs_k8_Y100000000000.txt dfs_k9_Y1000000000000.txt dfs_k10_Y2000000000000.txt
