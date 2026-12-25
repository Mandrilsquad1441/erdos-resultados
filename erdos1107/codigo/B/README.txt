verifyB -- independent exact verifier for the finite computation on Erdos #1107
================================================================================

Question (Erdos-Ivic): is every large n a sum of at most r+1 r-full numbers?
(m is r-full if p^r | m for every prime p | m; 1 is r-full; repetition allowed;
"at most" allows fewer summands.)  verifyB certifies, for r = 3 or 4 and a bound X,
  (a) the exact list of positive n < M that are NOT sums of at most r+1 r-full numbers, and
  (b) that every n in [M, X] IS such a sum (or it lists every n it could not certify),
hence that every n with E_r < n <= X is a sum of at most r+1 r-full numbers, E_r being
the largest exception found in (a).  It was written without looking at lanes/D/A.

Files
  verifyB.c             the verifier (C, pthreads)
  bruteB.c              literal brute force (full trial-division factoring + coin-change DP)
  brute.py              second literal brute force in Python; compares with a verifyB --dump
  checkreps.py          independent Python checker of explicit representations
                        (sum, number of summands, r-fullness of every summand by trial division)
  run_tests.sh          small validation suite (1 thread, < 3 min)        -> logs/run_tests.log
  run_fullsize_tests.sh full-size (M = 2^32) single-thread sub-range tests -> logs/full_r3_top.log
  logs/                 all test logs, exception lists, representations, dumps

Build:   cc -O3 -march=native -o verifyB verifyB.c -lpthread -lm
         cc -O3 -march=native -o bruteB bruteB.c


ALGORITHM
---------
1. F = all r-full numbers <= X, generated from the canonical form
        m = a^r * b_1^(r+1) * ... * b_{r-1}^(2r-1),   b_j squarefree, pairwise coprime, a >= 1.
   This representation exists and is unique: for p^e || m (e >= r), e = 0 mod r forces p to be in
   no b_j and p^(e/r) || a; e = j mod r (1 <= j <= r-1) forces p | b_j exactly once and
   p^((e-r-j)/r) || a.  Conversely every such product is r-full.  Enumeration: nested loops over
   b_{r-1}, ..., b_1 (squarefree sieve, gcd test against the product of the b's already chosen),
   then a <= floor((X/prod)^(1/r)) with an exact integer root (powl estimate + __int128 correction).
   Checks: (i) the sorted list has no duplicates; (ii) EVERY element is re-verified r-full by trial
   division by all primes p with p^r <= remaining cofactor, cofactor must end at 1 (exact: a prime q
   of an r-full m has q^r <= m); (iii) an independent DFS over prime powers p^e (e >= r) must give
   the identical list on all of [1, X]; (iv) a smallest-prime-factor sieve on [1, 10^7] must give
   exactly F ∩ [1, 10^7].
2. S2 = sorted, deduplicated list (uint32) of all sums of at most 2 elements of F that are < M
   (0, each c in F, all c + c' with c <= c'); built by explicit pair enumeration + radix sort.
3. T = bitset over [0, M) of the sums of at most r r-full numbers, computed as an exact SPARSE
   SUMSET  T = A (+) B  with A = S2 and B = {0} u F (r = 3), resp. B = S2 with a >= b (r = 4).
   [0, M) is cut into segments of 2^19 n held in a 64 KB L1-resident buffer; for each segment and
   each b, a per-b pointer walks the run of a in A with a + b in the segment and sets bit a + b.
   No shifted-OR of bitsets is used anywhere.  (A second kernel, --byteseg, writes one BYTE per n
   in 64 KB segments and packs bytes to bits with a multiply; both kernels give identical T.)
   Exactness: every sum of <= r r-full numbers that is < M splits as a + b with a, b < M in the
   lists (r = 3: (x1+x2) + x3; r = 4: (x1+x2) + (x3+x4)), so T is exactly S_{<=r} ∩ [0, M);
   conversely a bit is only ever set at a + b with a in A, b in B.
4. Exceptions below M: n in [1, M) is a sum of at most r+1 iff T[n - c] = 1 for some c in {0} u F,
   c <= n.  Done 64 n at a time: miss = ~T[n..n+63]; for c = 1, 8, 16, 27, ... (ascending)
   miss &= ~T[n-c .. n-c+63] (positions < 0 read as 0) until miss = 0 or c > n+63.  What is left is
   the exact exception list (written with --exc).
5. Main check of [M, X]: n = c + s with c in F, n - M < c <= n, s = n - c < M and T[s] = 1.
   Blocks of 2^18 consecutive n; the candidates are the c admissible for the whole block
   (Nend - M + 1 <= c <= N), tried SMALLEST FIRST (so s is near the top of T, where T is densest);
   miss-masks of 64 n are AND-NOTed with the 64-bit window of T at n - c; dense word-parallel passes
   while > 1/8 of the words still have a miss, then a sparse list of the remaining words; a block is
   done when every n in it has a witness.  Blocks are handed to threads by an atomic counter.
6. Every n left over ("quick-fail") gets an exhaustive two-stage search:
   stage A: all admissible single c (including those dropped at block edges);
   stage B: all pairs c1 >= c2 >= 1 in F with n - c1 - c2 in [0, M), testing whether n - c1 - c2 is
   a sum of at most r-1 (r = 3: binary search in S2; r = 4: some c3 in {0} u F with
   n - c1 - c2 - c3 in S2, via a small bitset below 10^8).
   Each found representation is decomposed into explicit summands and re-verified (sum + trial
   division).  ANY n still without representation is printed as UNRESOLVED and the run prints no
   certificate.  Nothing is assumed.
7. Self tests in the same run: --tcheck K compares K random T[s] (half in the top eighth of [0, M))
   with an exhaustive search straight from the lists; --spot K finds explicit representations of K
   random n (1/4 in (E_r, M), 3/4 in the main range), verifies them, writes them for checkreps.py;
   --dump N writes the minimal number of summands (capped at r+2) for n < N for comparison with
   the brute forces; counts of n <= 10^k that are sums of at most k' r-full numbers are printed.

Why a 1-bit cannot be false: bits of T are only written at a + b with a in S2 and b in {0} u F
(or S2); every S2 element is 0, an element of F, or a sum of two; every element of F was verified
r-full by trial division.  Any coverage claim in the main range uses such a bit plus one more
element of F (or two more plus an S2 / S3 lookup in stage B).  Completeness of F only matters for
the exactness of the exception list below M (it is cross-checked three ways, see step 1); an
incomplete F in the main range could only produce extra UNRESOLVED reports, never false coverage.

Implementation choices made deliberately different from the "obvious" approach: canonical-form
generation (not DFS; DFS is only a cross-check), sparse-sumset table in L1 segments instead of
shifted-OR layers, smallest admissible c first, word-mask block scheme with dense/sparse passes,
two independent table kernels, separate literal brute forces in C and Python.


VALIDATION (all logs in logs/; all runs single-thread)
------------------------------------------------------
* r = 3 exceptions below M: exactly the 45 numbers 5 6 7 12 13 14 15 20 21 22 23 31 38 39 46 47 53
  58 69 77 79 85 95 101 103 111 175 196 212 228 231 247 327 444 458 490 606 662 860 975 1167 1470
  1821 1967 2039 -- for M = 2^24, 2^26, 2^28 and M = 2^32 (i.e. exact up to 4.29e9).
* r = 4 exceptions below M: 1318 numbers, largest 150271, for M = 2^24 ... 2^32 (exact up to 4.29e9;
  list in logs/exc_r4_M2e32.txt, identical to logs/exc_r4_M2e28.txt).
* Counts of n <= N that are sums of at most k (known values reproduced):
    r=3, N=10^7 : 713  204292  8881821  9999955
    r=4, N=10^8 : 464  94293  9555487  98712504  99998682
  further values printed by verifyB (cross-check material for the other program):
    r=3, N=10^8 : 1645  1102938  91629415  99999955
    r=3, N=10^9 : 3721  5771124  935293507  999999955
* Brute force: the minimal number of summands (capped at r+2) for EVERY n in [0, 10^7] is
  byte-identical between verifyB --dump and bruteB, for r = 3 and r = 4 and for both table kernels;
  brute.py agrees on [0, 2*10^5).
* Table at final size, M = 2^32: popcount of T including 0:  r=3: 4054727289,  r=4: 4291353269;
  |S2| incl. 0: r=3 16249277, r=4 835592; F: 90619 cubefull <= 10^13 (also by independent Python),
  6236 4-full <= 10^12.  T checksums (single thread):  r=3: e4d23c4c97173025 (byte and bit kernels
  agree),  r=4: 51e7ff39d19efdc4.  A final 2-thread run MUST print the same "T: checksum".
* TCHECK at M = 2^32: 20000 (r=3) and 4000 (r=4) random T entries vs exhaustive list search: 0 mismatches.
* Work partition: 1, 3, 7 work units executed serially (--serial) give identical T checksum,
  identical exception and quick-fail files (r = 3 and 4).
* Explicit representations verified independently by checkreps.py: 3000 per run in 7 runs at
  M = 2^28 / 2^32 (n up to 9.99998e12 for r=3, 9.997e11 for r=4), plus 12.1 million fallback
  representations from the negative-control runs: 0 bad.  checkreps.py itself rejects a planted
  bad line (logs/checkreps_negative.txt).
* Negative control: with M deliberately below E_r (r=3: M=1024, r=4: M=2^17, n up to 10^7) every true
  exception in [M, 10^7] (1167 1470 1821 1967 2039; resp. 150271) is reported UNRESOLVED, and no
  certificate is printed.
* Full-size main-check samples (M = 2^32): r=3: contiguous [9.9e12, 1e13] and [5e12, 5.1e12]
  (2*10^11 n) plus 200 slices of 10^9 spread over [2^32, 10^13]; r=4: 200 slices of 10^9 over
  [2^32, 10^12] (20% of the range).  0 unresolved.  Quick-fails: 24 in [9.9e12, 1e13] (all n whose
  window (n-2^32, n] holds only 5-8 cubefull numbers; mean is 13.3), all resolved in stage B; none in
  the other 3*10^11 sampled n (r=3) and none in the 2*10^11 sampled n (r=4).


MEASURED COST (Apple M6, one thread, nice 10)
---------------------------------------------
  r=3, M=2^32: T build 52-60 s CPU (8.0e10 pairs); exceptions 0.15 s; main check 2.5-4.4e10 n/s
               (3.4-3.85e10 on contiguous 10^11 slices); thorough ~5 ms per quick-fail; peak RSS 680 MB.
  r=4, M=2^32: T build 130 s CPU (2.58e11 pairs; 162 s wall at ~80% CPU); main check 6.4e10 n/s;
               peak RSS 578-606 MB.


FINAL RUNS (2 threads, ~1.2 GB available; run them one after the other, not concurrently)
------------------------------------------------------------------------------------------
cd <scratch>/lanes/D/B
cc -O3 -march=native -o verifyB verifyB.c -lpthread -lm

# r = 3, X = 10^13   (estimate: 3.5-5 min wall; ~690 MB)
./verifyB -r 3 -X 1e13 -M 2^32 -t 2 --tcheck 200000 --spot 10000 \
    --exc final_r3_exceptions.txt --reps final_r3_reps.txt --fails final_r3_fails.txt > final_r3.log 2>&1
python3 checkreps.py final_r3_reps.txt
python3 checkreps.py final_r3_fails.txt 3
grep -E "checksum|EXCEPTIONS|MAIN quick|MAIN thorough|UNRESOLVED|CERTIFICATE|FATAL" final_r3.log

# r = 4, X = 10^12   (estimate: 1.5-2.5 min wall; ~620 MB)
./verifyB -r 4 -X 1e12 -M 2^32 -t 2 --tcheck 20000 --spot 10000 \
    --exc final_r4_exceptions.txt --reps final_r4_reps.txt --fails final_r4_fails.txt > final_r4.log 2>&1
python3 checkreps.py final_r4_reps.txt
python3 checkreps.py final_r4_fails.txt 4
grep -E "checksum|EXCEPTIONS|MAIN quick|MAIN thorough|UNRESOLVED|CERTIFICATE|FATAL" final_r4.log

Breakdown of the estimates (2 threads): r=3: T ~30-35 s, tcheck 200000 ~20 s (single-threaded),
main 10^13 n ~130-170 s, thorough (extrapolated <= a few thousand quick-fails) <= ~15 s.
r=4: T ~65-85 s, tcheck ~10 s, main 10^12 n ~8-10 s.

What a successful run looks like:
  "T: checksum e4d23c4c97173025" (r=3) / "T: checksum 51e7ff39d19efdc4" (r=4)
  "EXCEPTIONS: 45 ... largest = 2039" / "EXCEPTIONS: 1318 ... largest = 150271"
  "MAIN thorough pass: ... 0 UNRESOLVED"
  "CERTIFICATE: r=3: ... every n with 2039 < n <= 10000000000000 is a sum of at most 4 3-full numbers."
  and checkreps.py reporting 0 bad.
Progress lines every 30 s give an ETA and a restart point; an interrupted run can be resumed with
--lo <restart point> (that run then prints PARTIAL RESULT for its range; the exact part below M
is recomputed in every run).

Other options: --slices K L (sample K slices of L consecutive n; no certificate), --serial
(debug: run the per-thread work units one after another), --byteseg/--bitseg (table kernel),
--segw bytes (segment buffer size), --blk n (main-check block), --timetop f (timing only),
--dump N file, --sieve Y, --seed S, --nodfs.


DOUBTS / LIMITATIONS
--------------------
* The 2-thread code path was not executed here (my limit was 1 thread).  Threads write disjoint
  memory (own T segments, own result arrays) and only read shared data; the partition logic is
  tested with --serial.  The T checksum line of the final run is the end-to-end check of the
  parallel table build.
* The exception list is exact only below M = 2^32; numbers in [2^32, X] are certified one by one.
* Completeness of F above 10^7 rests on the canonical enumeration agreeing with the DFS (both mine)
  and with an independent Python count (90619 for r=3).  Soundness does not depend on it.
* Quick-fail totals for the full ranges were extrapolated from samples (worst region: the top of the
  r=3 range, 24 per 10^11); even 10^5 quick-fails would cost only minutes.
* For larger X (e.g. r=3 beyond ~3*10^13) the windows of cubefull numbers below n thin out (density
  ~ n^(-2/3)) and quick-fails grow quickly; the design is tuned for the two target runs.
