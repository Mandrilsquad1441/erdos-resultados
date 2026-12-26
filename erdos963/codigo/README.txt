Erdos #963, lane W12-01 (26 Dec 2026). Programs (all written for this work; C needs only a C compiler).

dimA2.c   Program A. DFS over dissociated subsets, elements in DECREASING order, D(B) = {sum c_b b, c in {-1,0,1}}
          kept as a bitset over [-T,T]; each level computes only the part later levels read.
          Modes:  check k F         is dim(S) <= k?  (prints a (k+1)-element witness if not)
                  count k F         number of dissociated j-subsets, j = 1..k+1
                  fcheck k F e      is there a dissociated (k+1)-subset containing e?
                  fcount k F e      number of dissociated j-subsets containing e, j = 2..k+1
                  allowed k F LO AW, fallowed k F x LO AW, profile k F LO AW CAP, improve ..., extend ..., search ...
                                    (search tools used to FIND the construction; not needed to verify it)
dimB2.c   Program B, written separately. DFS in INCREASING order; each level writes only a level-dependent value
          range of the signed-sum bit array and zeroes the rest.
          Usage:  dimB2 m F [e]      counts of dissociated j-subsets (j=1..m) [containing e]; reports whether an
                                     m-subset exists and, if so, re-checks it by listing its 2^m subset sums.
dimB.c    First version of B (no level ranges), with the stale-bits fix; it agrees with A and dimB2 on {1..43} and on the
          45-element control (re-tested 26 Dec 12:05).
dimA.c    First version of A (slower, same method); used only for the k=6 removal searches.
brute.py  Brute force: number of dissociated j-subsets of {1..N} (python3 brute.py 43 4 -> 99133).
knuth_est.py  Knuth random-path estimate of the number of dissociated subsets (planning only).
edfs_driver.py, cliques.py  Search drivers (planning only; they call dimA2).

Verification of the result (P = datos/P_163.txt, E = new elements above 160):
  for e in E: ./dimA2 fcount 8 P e ; ./dimB2 9 P e     -> last count (9-subsets) is 0, counts j=1..8 agree.
  Together with A276661(9) = 161 (no 9-element distinct-subset-sum set inside {1..160}) this proves dim(P) <= 8.
Controls: see datos/controles.txt.
Note: in datos/verif_B_*.txt the first runs print "RESULT: no dissociated 9-subset (dim <= 8)" in forced mode; the
message was later changed to "no dissociated 9-subset contains e" (only the printf changed); the counts are the result.

Search logs (datos/busqueda/, all from program A only): perfil_k8_* = profile of {1..160} (4,018,997,609 dissociated
8-subsets; for each x in [161,224] the obstructing 8-subsets, single and pair removals that free x);
F_k8_* = fallowed outputs; busqueda_exacta_R156.log = exact search over E for {1..160}\{156} (best |E| = 4);
k6_*, k7_* = the unsuccessful k=6 and k=7 searches mentioned in section 6 of the body.
k6 note: the k6_* files come from the "search" mode (dimA.c / dimA2.c); the k=6 extensions {1..m} u E (34<=m<=43,
E in (m, m+64]) were run interactively with the "extend" mode and are not logged here; all gave at most 45.
edfs_driver.py contains absolute paths of the lane folder; edit L= to rerun it.
