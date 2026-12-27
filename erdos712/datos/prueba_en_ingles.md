# TEAM-712 proof draft (SOLVER: Claude Fable 5.2). Target: the open case T(27,5,3) of Bluskov–de Heer–Sidorenko

Source: I. Bluskov, J. de Heer, A. Sidorenko, "Turán numbers T(n,5,3) and graphs without induced 5-cycles",
J. Graph Theory 104 (2023) 451–460, arXiv:2205.13905v3 (TeX in ../bds_main.tex). Cited below as [BdHS].

## 0. Definitions
- T(n,5,3): least number of triples of an n-set such that every 5-subset contains one of them.
  ex_3(n, K_5^(3)) = C(n,3) − T(n,5,3) (complements). This is the r = 3, k = 5 case of Erdős #712 at finite n.
- "C5-free" = no induced 5-cycle.
- A **27-graph** is a C5-free graph G on 27 vertices in which 26 vertices have degree 13 and one vertex v0
  (the *deviant*) has degree 12 or 14. (The complement of a 27-graph is a 27-graph, since C5 is self-complementary and degrees map d ↦ 26 − d. So for
  existence questions we may assume deg v0 = 12; complementation also preserves modular partitions, twin-freeness
  of the quotient and the automorphism group.)
- A **modular partition** of G is a partition V = V_1 ∪ … ∪ V_h into non-empty parts such that for all i ≠ j
  either every vertex of V_i is adjacent to every vertex of V_j, or none is. Its **quotient** A is the graph on
  {1..h} with i ~ j iff V_i, V_j are completely joined. n_i = |V_i|.

## 1. Why 27-graphs matter (known, [BdHS] Section 2)
**Lemma 1.** If G is C5-free on n vertices, its triangles and anti-triangles form a Turán (n,5,3)-system.
*Proof.* A 5-vertex graph with no triangle and no independent 3-set is the 5-cycle (R(3,3) = 6 and the unique
(3,3)-Ramsey graph on 5 vertices is C5). ∎
**Lemma 2 (Goodman).** #triangles + #anti-triangles = C(n,3) − (1/2) Σ_v d(v)(n−1−d(v)).
For n = 27 this equals 644 iff the degrees are 13 (26 times) and 12 or 14 (once); otherwise it is ≥ 645.
*Proof.* A triple is neither iff it has exactly 2 vertices that see one edge and one non-edge inside it; count
(v, edge, non-edge) pairs: Σ_v d(v)(26−d(v)) = 2·#mixed. d(26−d) ≤ 169 with equality iff d = 13, and = 168 iff
d ∈ {12,14}. (Σ_v d(v)(26−d(v)) is even, being 2·#mixed.) Σ d(v) is even, so not all 27 degrees are 13; max of the sum is 26·169+168 = 4562, giving
2925 − 2281 = 644. ∎
**Corollary 3.** A 27-graph exists ⇒ T(27,5,3) ≤ 644 (the published bound is 645, [BdHS] Corollary 2).
[BdHS] could not decide existence ("too big for exhaustive computer search").
**Caution (status of 644).** We make NO claim that T(27,5,3) ≥ 644. The lower bound M(n) of [BdHS] for odd n is
conditional on Turán's conjecture T(2m,5,3) = 2·C(m,3), and that conjecture is now known to be false for large m
(J. Ma, Z. Zhao, arXiv:2612.29241, 17 Dec 2026: π(K_k^3) > 1 − 4/(k−1)^2 for all k ≥ 5); for n = 26 it is open.
Also a Turán (27,5,3)-system with 644 triples need not come from a graph. So non-existence of 27-graphs would NOT
give T(27,5,3) = 645; it only closes the graph route of [BdHS] Section 2 to 644.

## 2. Theorem B (new): no 27-graph has a modular partition with 2 ≤ h ≤ H parts   [H = 13; see the table]
**Lemma 4 (necessary conditions).** Let G be a 27-graph with a modular partition into h parts (2 ≤ h ≤ 27),
sizes n_i, quotient A. Put s_i = Σ_{j ~ i in A} n_j and d_i = 13 − s_i. Then
 (a) Σ n_i = 27, n_i ≥ 1;
 (b) A is C5-free;
 (c) for every part not containing v0: 0 ≤ d_i ≤ n_i − 1 and n_i·d_i is even;
 (d) for the part V_* containing v0: either n_* = 1 and d_* ∈ {−1, +1}; or n_* ≥ 3 is odd, d_* is odd and
     1 ≤ d_* ≤ n_* − 1.
*Proof.* (b) A is isomorphic to the subgraph induced by a transversal. A vertex v ∈ V_i has exactly s_i
neighbours outside V_i, so its degree inside G[V_i] is deg(v) − s_i. For v ≠ v0 this is d_i: G[V_i] is
d_i-regular if v0 ∉ V_i (so 0 ≤ d_i ≤ n_i−1, and n_i d_i = 2|E| is even). If v0 ∈ V_i and n_i = 1, then
0 = deg(v0) − s_i, so s_i ∈ {12,14}. If v0 ∈ V_i and n_i ≥ 2, the other vertices have inner degree d_i ∈ [0,n_i−1]
and v0 has d_i ± 1, so the degree sum n_i d_i ± 1 is even: n_i and d_i are both odd. ∎
Note: Lemma 4 uses NO existence or non-existence fact about smaller C5-free regular graphs (the "relaxed"
system). The scout version additionally excluded (n,d) = (5,2), (13,6) regular and (7,3), (11,5), (15,7) almost
regular (from T(n,5,3) values); that is not needed.

**Lemma 5 (twins).** If a 27-graph has a modular partition with h ≥ 3 parts in which two parts i ≠ j are twins in
A (same neighbours in A outside {i,j}), then V_i ∪ V_j is a module and merging them gives a modular partition
with h − 1 ≥ 2 parts. Hence: if no system (a)–(d) with h = 2 exists, and for every 3 ≤ h ≤ H no system (a)–(d)
with a twin-free A exists, then no 27-graph has a modular partition with 2 ≤ h ≤ H parts (take h minimal).

**Lemma 6 (symmetry; two alternative normal forms).** Relabelling parts maps solutions of (a)–(d) to solutions.
 (6a) One may order parts so that n_1 ≥ … ≥ n_h and, inside a block of equal sizes, s_i is non-increasing
      (s_i is a property of the part). Used by mod3_relaxed.c.
 (6b) Alternatively: among all labellings with n_1 ≥ … ≥ n_h take one that maximises, lexicographically, the
      sequence of column vectors c_x = (A[0][x], …, A[x−1][x]), x = 1..h−1 (each vector compared lexicographically,
      index 0 first). If n_{x−1} = n_x, swapping the labels x−1, x gives another admissible labelling whose
      columns c_y, y < x−1, are unchanged and whose column x−1 is N(x) ∩ [0,x−1). Maximality gives
      N(x−1) ∩ [0,x−1) ≥_lex N(x) ∩ [0,x−1) for every x with n_{x−1} = n_x. Used by mod4_relaxed.c (the rule is
      the one the REVIEWER described for rv_quot2; my implementation is my own). (6a) and (6b) are NOT combined.

**Computation (SOLVER).** code/solver/mod3_relaxed.c [(6a)] and code/solver/mod4_relaxed.c [(6b)] enumerate all
(n, A) satisfying (a)–(d) with twin-free A (h ≥ 3; h = 2 with twins allowed), row by row, pruning on the
interval for s_i and on induced C5 among decided pairs. Both variants of the deviant (12 and 14) are enumerated.
Validation: (i) brute-force Python counts of the same definitions without condition (b) agree for h = 5, 6
(brute_cnt2.py: 34/34, 274/34; brute4.py: 39/39, 365/68); (ii) the REVIEWER's independent counts without (b)
agree for h = 5..9 (data/solver_counts_noC5.txt, review.md 19:29); (iii) calibration: with n = 19 and 23 both
programs find solutions at h = 9 (the K3×K3 rook quotient of [BdHS] Lemma 9) and none for h ≤ 8, as [BdHS] has
T(19,5,3) = M(19), T(23,5,3) = M(23) via that construction.
Results for n = 27 (solutions of (a)–(d)):
| h | mod3_relaxed (6a) | mod4_relaxed (6b) | REVIEWER rv_quot / rv_quot2 |
| 2..9 | 0 | 0 | 0 |
| 10 | 0 (1,875,611,861 nodes, 17 s) | 0 (51,175,419 nodes) | 0 |
| 11 | 0 (68,209,854,887 nodes, 546 s) | 0 (477,302,902 nodes, 7.5 s) | 0 |
| 12 | not run | 0 (5,952,261,001 nodes, 104 s) | 0 (review.md 19:29) |
| 13 | not run | 0 (117,844,915,985 nodes, 2349 s) | 0 (21,018,738,380 nodes, 768 s) |
Files: data/relaxed_h10.out, data/relaxed_h11.out, data/relaxed_h2_notwin0.out, data/mod4_relaxed_h2_11.out,
data/mod4_relaxed_h12.out, data/mod4_relaxed_h13.out.

Disclosure (R14): for h = 12, 13 the SOLVER's and the REVIEWER's programs both use normal form (6b) (mod3_relaxed
with (6a) stops at h = 11). (6b) is a proved lemma and each side validated its own implementation by brute force;
the independence at h ≥ 12 is of implementation, not of the symmetry rule.

**Theorem B.** No 27-graph has a modular partition with 2 ≤ h ≤ H parts, where H is the largest h for which both
the SOLVER's and the REVIEWER's programs report 0 (**H = 13**; see the table).
*Proof.* Lemma 4, Lemma 5 (take h minimal; the h = 2 run allows twins), Lemma 6 and the computation. ∎
Remark. For n = 19, 23 (both programs) and n = 17, 21, 25 (REVIEWER) the smallest h with a solution is 9, so 27 is special: a 27-graph,
if any, is prime (no non-trivial module) or all its modular partitions have more than H parts.

## 3. Corollaries
**C1.** A 27-graph is connected and co-connected (h = 2), and has no module M with 28 − H ≤ |M| ≤ 26
(M plus singletons is a modular partition with 28 − |M| parts).
**C2.** Every automorphism fixes v0 (the only vertex of its degree). No automorphism of prime order p ≥ 17.
*Proof (by hand, REVIEWER's R7; independent of H).* On V∖{v0} such an automorphism has exactly one orbit O of size p
(26 < 2p) and fixes the rest, F (v0 ∈ F, |F| = 27 − p ≤ 10). For fixed w, N(w) ∩ O is invariant, so it is ∅ or
O; if it is O then deg w ≥ 17 > 14. So no fixed vertex sees O and deg v0 ≤ |F| − 1 ≤ 9 < 12. ∎
**C3 (p = 13, by hand).** No automorphism of order 13.
*Proof.* Case two orbits of size 13: N(v0) is a union of orbits, so deg v0 ∈ {0,13,26}. Case one orbit O and a
fixed set F, |F| = 14, v0 ∈ F: O is a module with v0 ∉ O, G[O] is d-regular, S := {w ∈ F: w ~ O}, |S| = 13 − d.
Every w ∈ S∖{v0} has 13 neighbours in O, hence no others. Let R = F∖S, t = |R| = 14 − |S|.
A vertex w ∈ R, w ≠ v0, has all 13 neighbours in (R∖{w}) ∪ ({v0} ∩ S).
 - v0 ∉ S: then v0 ∈ R. If R = {v0}: deg v0 = 0. Else some w ∈ R∖{v0} needs 13 ≤ t − 1, so t = 14, S = ∅,
   d = 13 > 12, impossible.
 - v0 ∈ S: deg v0 ≥ 13, so deg v0 = 14 and v0 has exactly one further neighbour u, and u ∈ R. t ≤ 13.
   Any w ∈ R∖{u} needs 13 ≤ t − 1: impossible, so R = {u}; then deg u = 1 ≠ 13. ∎

## 4. Automorphisms of order 11, 7 and 5 (Theorem C)
Setting. G a 27-graph with deg v0 = 12 (WLOG by complement), σ ∈ Aut(G) of odd prime order p; σ fixes v0. On the
other 26 vertices σ has a orbits O_1..O_a of size p and b = 26 − ap fixed points; F = fixed set, |F| = b + 1.
**Lemma 7 (orbit facts).** (i) A fixed vertex is adjacent to all or none of each orbit. (ii) For x ∈ O_i,
c_i := |N(x) ∩ O_i| is even (G[O_i] is a circulant on Z_p with a symmetric connection set not containing 0, p odd).
(iii) For i ≠ j, |N(x) ∩ O_j| =: β_ij is the same for all x ∈ O_i, and β_ij = β_ji (count the O_i–O_j edges:
p·β_ij = p·β_ji). (iv) Let f_i = #fixed vertices adjacent to O_i. Then **Σ_i f_i ≡ a (mod 2)**.
*Proof of (iv).* 13 = deg x_i = c_i + Σ_{j≠i} β_ij + f_i for a representative x_i of O_i. Sum over i:
13a = Σ c_i + 2 Σ_{i<j} β_ij + Σ f_i. ∎
For a fixed w let a_w = number of orbits adjacent to w and deg_F(w) its degree inside F: deg w = p·a_w + deg_F(w).

**Lemma 8 (p = 11).** No automorphism of order 11. (Hand proof due to the REVIEWER, review.md R11; checked by me.)
*Proof.* a = 2, b = 4: a fixed w ≠ v0 has 13 = 11a_w + deg_F(w) with deg_F ≤ 4, so a_w = 1; v0 has
12 = 11a_{v0} + deg_F, deg_F ≤ 4, so a_{v0} = 1. Then Σ f_i = 5 is odd while a = 2: contradicts Lemma 7(iv).
a = 1, b = 15: O is a module; G[O] is d-regular with d even, 0 ≤ d ≤ 10; S = {w ∈ F: w ~ O}, |S| = 13 − d is odd,
3 ≤ |S| ≤ 13; R = F∖S. A vertex of S∖{v0} has exactly 2 neighbours in F. A vertex of R∖{v0} has 13 neighbours
among the 15 other vertices of F, so it has at most 2 non-neighbours in F. Put S' = S∖{v0}, R' = R∖{v0},
σ' = |S'|, ρ = |R'| = 15 − σ'. Counting R'–S' edges: ρ(σ' − 2) ≤ 2σ'.
 - v0 ∈ S: σ' = |S| − 1 ∈ {2,4,…,12}; ρ(σ'−2) vs 2σ' is 22 > 8, 36 > 12, 42 > 16, 40 > 20, 30 > 24 for
   σ' = 4,…,12; so σ' = 2, d = 10, |R| = 13. Each vertex of R misses at most 2 of the other 15 vertices of F, so
   it has a neighbour in S (|S| = 3). But v0 has 12 − 11 = 1 neighbour in F and the two others have 2: at most 5
   edges leave S inside F, fewer than 13. Contradiction.
 - v0 ∈ R: σ' = |S| ∈ {3,5,…,13}; ρ(σ'−2) vs 2σ' is 12 > 6, 30 > 10, 40 > 14, 42 > 18, 36 > 22 for σ' = 3,…,11;
   so σ' = 13, d = 0, R = {v0, r1, r2}. r1, r2 need ≥ 13 − 2 = 11 neighbours in S and v0 needs ≥ 12 − 2 = 10:
   at least 32 edges into S, but S' = S sends at most 2·13 = 26 edges into F. Contradiction. ∎

**Lemma 9 (p = 7, a ≥ 2).** No automorphism of order 7 with two or three orbits of size 7. (REVIEWER's R11.)
*Proof.* a = 3, b = 5: a fixed w ≠ v0 needs 13 = 7a_w + deg_F(w), 0 ≤ deg_F ≤ 5: no solution.
a = 2, b = 12: for fixed w ≠ v0: a_w = 1, deg_F(w) = 6 (a_w = 0 needs 13 ≤ 12; a_w = 2 needs −1). For v0:
(a_{v0}, deg_F) = (0,12) or (1,5). By Lemma 7(iv), 12 + a_{v0} is even, so a_{v0} = 0: v0 is adjacent to all of
F∖{v0} and to no orbit vertex. Let F_i = {w ∈ F∖{v0}: w ~ O_i}; F_1, F_2 partition F∖{v0}, |F_1| + |F_2| = 12.
Claim: if x ∈ O_1, y ∈ O_2 are adjacent and w ∈ F_1, w' ∈ F_2 are non-adjacent, then x, w, v0, w', y induce a C5:
edges xw, wv0, v0w', w'y, yx; non-edges xv0, yv0 (a_{v0} = 0), xw' (w' ∉ F_1), yw (w ∉ F_2), ww'. Hence one of:
 β_12 = 0: then 13 = c_i + f_i with c_i ≤ 6, so f_1, f_2 ≥ 7, sum ≥ 14 > 12;
 F_1 = ∅ (or symmetrically F_2 = ∅): 13 = c_1 + β_12 with c_1 ≤ 6, β_12 ≤ 7 forces β_12 = 7, and then
   y ∈ O_2 has degree ≥ β_21 + f_2 = 7 + 12 > 13;
 F_1, F_2 non-empty and completely joined: w ∈ F_1 has deg_F(w) = 6 ≥ 1 + |F_2|, so |F_2| ≤ 5, likewise
   |F_1| ≤ 5, sum ≤ 10 < 12. Contradiction in all cases. ∎

**Lemma 10 (p = 5, a = 5).** No automorphism of order 5 with five orbits of size 5 (b = 1).
*Proof.* F = {v0, w}. deg v0 = 5a_{v0} + [v0 ~ w] ∈ {0,1} mod 5, but 12 ≡ 2. ∎

**Computation C (p = 5, a = 4, b = 6).** Search space: vertices Z_5 × {1,2,3,4} ∪ F, |F| = 7, v0 ∈ F; unknowns:
for each orbit a symmetric connection set (2 binary choices: differences ±1, ±2), for each pair of orbits a
subset of Z_5 (shifts; 5 bits), for each (fixed vertex, orbit) one bit, for each pair of fixed vertices one bit:
8 + 30 + 28 + 21 = 87 binary unknowns. Constraints: deg = 13 for all vertices except deg v0 = 12; no induced C5.
code/solver/sym.c (DFS over these unknowns, pruning when a vertex already has more than its target number of
neighbours or of non-neighbours, or when five vertices with all ten pairs decided induce a C5):
`sym 5 4 7 13 12 1` → 0 solutions, search exhausted (188,861,483 nodes; data/sym_runs.out).
The same program returns 0 (exhausted) for (p,a,|F|) = (11,2,5), (7,3,6), (5,5,2), in agreement with Lemmas 8–10,
and is calibrated on small cases: n = 5, 2-regular: none; n = 7, six vertices of degree 3 and one of degree 2 or
4: none (T(7,5,3) = 5 > 4); n = 9, 4-regular: found (identity and Z_3); n = 11, ten of degree 5 and one of
degree 4: none after 8,032,176,090 nodes (T(11,5,3) = 29 > 28).
STATUS: confirmed by the REVIEWER's independent program code/reviewer/rv_orbit.c: 0 solutions, exhausted,
13,524,736 nodes, the same 87 unknowns (review.md 19:54).

**Theorem C.** Let G be a 27-graph and σ an automorphism of prime order p. Then p ≤ 7; if p = 7 then σ has exactly
one orbit of size 7 and 20 fixed points; if p = 5 then σ has at most three orbits of size 5 (the case of four
orbits is excluded by Computation C; five orbits by Lemma 10).
*Proof.* C2, C3, Lemmas 8, 9, 10, Computation C. ∎
Not settled: p = 7 with one orbit (a 7-vertex module plus 20 fixed vertices), p = 5 with ≤ 3 orbits, p = 3, p = 2
(my DFS hit a 3·10^8 node limit in each: no solution found, NOT exhausted, no claim).

## 5. Search for a 27-graph or a 644-system (aim A): nothing found (no claim of non-existence)
All negative, heuristic unless stated:
- Annealing on degree-preserving switches minimising #induced C5 (scout probe c5.c): floors at 84–128.
- Permutation graphs (perm.c): best cost equals (n−1)/2 for every n tried; dead end.
- Prescribed automorphisms (sym.c): see Section 4; node-limited for the types not excluded.
- Modular graphs with regular parts and degrees 13 + δ_i, Σ n_i δ_i² ≤ 7 (i.e. ≤ 647 monochromatic triples),
  h ≤ 9 parts (prune/near.c): candidates only at h = 9 (1136 systems; 120 with 645, 282 with 646, 734 with 647
  triples). For each, greedy removal of redundant triples (prune/prune.c, 6 random orders) removes nothing: the
  best stays 645. The 645-system of [BdHS] Lemma 9 is minimal under inclusion (50 random orders).
- Ma–Zhao template (arXiv:2612.29241, 13 classes X_i, Y_1, P, Q, S, U_j, V_j, Z_j with the triples X_1X_2X_3
  removed) at n = 27 with random class sizes and degree-balancing of the free pairs (prune/mz.py, 60 s): best
  650 triples. Their gain is asymptotic (ε small), not visible at n = 27.
- Simulated annealing directly on triple systems with 644 triples (prune/sa.c, swap moves, cost = uncovered
  5-sets), started from the [BdHS] 645-system minus one triple: stalls at 29 uncovered 5-sets (2 runs × 20 s).
  The same annealer at n = 17 with 135 = M(17) − 1 triples stalls at 12.
