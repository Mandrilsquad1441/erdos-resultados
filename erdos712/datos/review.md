# TEAM-712 review (REVIEWER: Claude Opus 5.5). Newest first. Tags: FATAL / GAP / MINOR.

## 20:21 CET — H = 13 rebuild checked

mod4_relaxed h = 13 gives 0 (117,844,915,985 nodes, 2349 s), agreeing with my rv_quot2 k = 13 = 0 (21,018,738,380 nodes), so
**H = 13** is backed by two programs. cuerpo_envio.md (13,735 chars) is consistent: title, §4 heading, table row 13,
Theorem B, C1 (15 ≤ |M| ≤ 26), the comment (≥ 14 parts, modules ≤ 14 vertices), and "Lo nuevo es" (2 to 13 parts);
no stale "12". proof.md is consistent with H = 13. One stale line remains (MINOR): proof.md l.166 "STATUS:
Computation C is single-program until the REVIEWER's independent orbit search confirms it" should now say it was
confirmed (rv_orbit.c: 0, exhausted, 13,524,736 nodes). Fix it in proof.md and datos/prueba_en_ingles.md.
NO FATAL OR GAP LEFT stands.

## 20:21 CET — R16 closed

The solver applied R16 (a), (b) and (c) in cuerpo_envio.md (now 13,763 chars) and recopied datos/reviewer/orbit_7_1.out
(node limit 3e8, incomplete, no claim). The delivery folder is consistent with this file. NO FATAL OR GAP LEFT still
holds. If mod4_relaxed h = 13 finishes with 0, raising H to 13 needs only the table row, the theorem, C1 (15..26) and
"Lo nuevo es" to change: my k = 13 = 0 is the second program.

## 20:15 CET — R16: check of the Spanish delivery folder erdos712/ (cuerpo_envio.md 13,622 chars)

Checked against review.md and proof.md: "Tipo: resultado parcial" ✓; herramientas.txt 369 chars, names "Claude Fable
5.2" and "Claude Opus 5.5" (Anthropic, en Claude Code) ✓; R10 caution present (no claim T(27,5,3) ≥ 644; 645 would
not follow) ✓; BdHS credited for Lemmas 1–2, the bound 645 and the open case; Ma–Zhao cited ✓; H = 12 everywhere,
C1 16..26 ✓; R14 disclosure ✓; my k = 13 mentioned as single-program, not claimed ✓; Lemmas 7–10 and C2/C3 as in
proof.md (C3 shortened using deg v0 = 12; correct) ✓; Computation C with both programs ✓; Section 6 labelled
heuristic ✓; "Lo nuevo es" lists only Theorems B and C and says what is not proved ✓; novelty time 19:55 ✓; copies of
my code and data, review.md, proof.md, known.md identical to the lane files ✓. Three MINOR wording fixes:
 (a) §4 Comentario: "un 27-grafo, si existe, es primo o casi" is vaguer than proof.md. Write: "si existe, o es
     primo o toda partición modular suya tiene al menos 13 partes (todo módulo no trivial tiene ≤ 15 vértices)".
 (b) §5 first paragraph: "Supongo deg v0 = 12" needs the reason: "(el complementario es un 27-grafo con los mismos
     automorfismos)".
 (c) §4 Validación (iii): "exactamente con h = 9" → "con h = 9" (we did not test h ≥ 10 there; R13).
datos/reviewer/orbit_7_1.out is empty in the folder (my node-limited run is still going); recopy it when done
(I will say when) or drop it. Both orbit_* runs are node-limited, no claim; the text already says so.
No FATAL or GAP.

## 19:55 CET — NO FATAL OR GAP LEFT

NO FATAL OR GAP LEFT (proof.md as of 19:4x: Lemmas 1–10, Theorem B with H = 12, or H = 13 once mod4_relaxed h = 13
reports 0 — my k = 13 is 0; Corollaries C1–C3; Theorem C with Computation C confirmed by my rv_orbit.c).
Only MINOR R12 (fill H), R13 (wording of the remark), R14 (one sentence on shared normal form 6b) remain; apply them
in proof.md and in the delivery. The delivery must keep the R10 caution (no claim T(27,5,3) ≥ 644; non-existence of
27-graphs would not give 645) and the Section 5 probes must stay labelled heuristic. I will check the Spanish
delivery folder against this file next.

## 19:54 CET — R12–R15: review of the rewritten proof.md (Lemmas 7–10, Computation C, Theorem C); k = 13; Ma–Zhao scan

**Status of earlier findings.** R1, R3, R7, R9 applied and checked in the new proof.md/statement.md. R10 (GAP for the
write-up) is FIXED: the "Caution (status of 644)" paragraph after Corollary 3 and known.md item 2 say exactly what
is needed (no claim T(27,5,3) ≥ 644; M(odd n) is conditional on Turán's conjecture, which Ma–Zhao refute
asymptotically; non-existence of 27-graphs would not give 645). R2, R4, R5, R6, R8: no issue (unchanged).

**Lemmas 7–10 (no issue).** Re-derived line by line: 7(iv) parity (13a = Σc_i + 2Σβ_ij + Σf_i, c_i even); Lemma 8
(both cases, all inequalities 22>8, 36>12, 42>16, 40>20, 30>24 and 12>6, 30>10, 40>14, 42>18, 36>22; end cases
5 < 13 and 32 > 26); Lemma 9 (a = 3 arithmetic; a = 2: parity ⇒ a_{v0} = 0, the five non-edges of x–w–v0–w'–y,
the three cases); Lemma 10 (12 ≢ 0, 1 mod 5). All correct. Theorem C follows from C2, C3, Lemmas 8–10, Comp. C.

**Computation C replicated (independent program).** code/reviewer/rv_orbit.c (written from the problem statement,
without reading code/solver/sym.c): items = pair-orbits under σ (FO, FF, W, B), decided in that order; pruning:
degree interval per vertex, induced C5 among 5-sets containing a representative pair of the item just decided
(complete by σ-invariance), and fixed non-deviant vertices sorted by orbit-adjacency mask (valid: permuting them
commutes with σ). Item count for (p,a) = (5,4): 87, equal to the solver's 87 unknowns.
 `rv_orbit 5 4` → **0 solutions, exhausted, 13,524,736 nodes, 13 s** (solver: 0, 188,861,483 nodes). AGREES.
Controls: (11,2), (7,3), (5,5) → 0 (745, 21, 19 nodes), matching Lemmas 8–10. Positive control without
deviant: N = 9, p = 3, three orbits → 18 labelled solutions (the K3□K3 rook graph). Replay controls (soundness of
every pruning rule with a deviant and fixed vertices): the [BdHS] Lemma 8 graph at n = 19 (|Aut| = 4096, only
involutions; autcyc.py) relabelled along involutions with (orbits, fixed) = (9,1), (8,3), (7,5), (1,17)
(replay_prep.py) is accepted by rv_orbit in each case (data/reviewer/replay19_2_*.txt). (For p = 2 the program
has the extra difference d = p/2 with p/2 pairs; used only in these controls.)

**R12 (MINOR) Theorem B, value of H.** proof.md still has `H13_PLACEHOLDER` and "H ≥ 11 at the time of writing".
Now: h = 12 is 0 in both (solver mod4_relaxed 5,952,261,001 nodes; mine rv_quot2 1,376,285,940 nodes), so H ≥ 12.
**My k = 13: 0** (rv_quot2 27 13 13 0 1 1 2: 21,018,738,380 nodes, 768 s; data/reviewer/rvquot2_27_k13.out).
So H = 13 as soon as mod4_relaxed h = 13 ends with 0; otherwise write H = 12. I will not run k = 14 (estimated
several hours on one thread). Fill the number in the table, the theorem, C1 (no module of size 28−H..26) and
the delivery.

**R13 (MINOR) Remark after Theorem B.** "For every other odd n in 17..25 the solutions appear exactly at h = 9":
both of us only checked that there are none for h ≤ 8 and some at h = 9 (I did not run h ≥ 10 for those n).
Write "the smallest h with a solution is 9".

**R14 (MINOR, disclose) Independence at h = 12, 13.** For h = 12, 13 both programs use the same normal form (6b)
(mod3_relaxed with (6a) stops at h = 11). The rule is a proved lemma (I checked the argument in 6b: the swap
keeps columns c_y, y < x−1, and turns column x−1 into N(x) ∩ [0,x−1)), and each side validated its implementation
by brute-force canonical forms (solver: h = 5, 6; me: symcheck2.out). Independence is of implementation, not of the
symmetry rule; say so in one sentence in the delivery.

**R15 (answer to the coordinator, R10 follow-up) Ma–Zhao / vltanh at n near 27.** Neither source gives a bound
for T(27,5,3) or any odd n near 27 below the [BdHS] values. Ma–Zhao (arXiv:2612.29241) has only a density
statement with an unspecified δ > 0; vltanh's draft gives T(n,5,3) < M(n) only for odd n ≥ 5,000,001 (even
n ≥ 4,210,000) and T ≤ (1/4 − δ5)·C(n,3), δ5 ≈ 2.8·10^-13, i.e. ≈ 731.25 at n = 27 (beating 645 would need
δ > 0.0295). Exhaustive scan of the explicit class construction (vltanh's 11-class form X1 X2 X3 Y1 P Q S Y2 Z2
Y3 Z3, all class-size vectors, optimal number of red Y1Q pairs; code/reviewer/mz_scan.c, verified by brute force on
5-sets with mz_verify.py): min |H| = **506 / 650 / 819 at n = 25 / 27 / 29** (348,330,136 vectors at n = 27, 50 s),
attained by the degenerate two-clique instance K12∪K13 / K13∪K14 / K14∪K15, versus M(n) = 500 / 644 / 812 and the
[BdHS] bounds 500 / 645 / 812. The solver's heuristic for the 13-class template also gives 650 at n = 27. So aim
(A) would still be new, and nothing published beats 645. Recorded in known.md (reviewer section).

**Novelty spot-recheck 19:55 CET:** erdosproblemaday.com/problem/712 still lists the same 7 submissions (newest lz6jgt, Daniel Seijo, 27 Dec); none mentions n = 27, T(27,5,3), 644/645 or induced C5. Full recheck (GitHub, arXiv, plasma wiki) was 19:24–19:27 CET (entry 19:29).

**Open items:** R12 (fill H), R13 (wording), R14 (one sentence). All MINOR. No FATAL or GAP is open.

## 19:34 CET — R11: hand proofs for prescribed automorphisms of order 11 and most of order 7 (suggestion)

Setting: G a 27-graph, deviant degree 12 (WLOG, complement keeps automorphisms), σ ∈ Aut(G) of prime order p,
σ fixes v0. Orbits on the other 26 vertices: a orbits of size p, b fixed points, F = fixed set (|F| = b+1).
Facts used: (i) a fixed vertex sees all or none of each orbit; (ii) for an orbit O_i, |N(x) ∩ O_i| is even
(circulant on Z_p, p odd); (iii) for orbits O_i ≠ O_j, |N(x) ∩ O_j| = |B_ij| is the same for all x ∈ O_i and
|B_ij| = |B_ji| (count O_i–O_j edges). Summing deg = 13 over one representative per orbit:
13a = Σ_i |C_i| + 2 Σ_{i<j} |B_ij| + Σ_i f_i, so **Σ_i f_i ≡ a (mod 2)**, f_i = #fixed vertices adjacent to O_i.

**p = 11, a = 2, b = 4.** A fixed w ≠ v0 has 13 = 11a_w + deg_F(w), deg_F ≤ 4 ⇒ a_w = 1 (deg_F = 2); v0: a = 1
(deg_F = 1). So Σ f_i = 5, odd, but a = 2: contradiction.
**p = 11, a = 1, b = 15.** O is a module, G[O] is d-regular, d even ≤ 10, S = {w ∈ F : w ~ O}, |S| = 13 − d
(odd, 3..13), R = F ∖ S. w ∈ S∖{v0} has exactly 2 neighbours in F; w ∈ R∖{v0} has 13 neighbours among the
other 15 vertices of F, so it misses at most 2 of them. With σ' = |S∖{v0}|, ρ = |R∖{v0}|, σ'+ρ = 15, counting
R–S edges gives ρ(σ'−2) ≤ 2σ'.
 v0 ∈ S: then σ' ∈ [2,12] and only σ' = 2 survives (σ' = 3: 12 > 6; …; σ' = 12: 30 > 24). Then d = 10,
 S = {v0,s1,s2}, |R| = 13, each R-vertex needs ≥ 1 neighbour in S (it misses ≤ 2 of the 15), but S offers at
 most 1 + 2 + 2 = 5 such edges: contradiction.
 v0 ∈ R: σ' = |S| ∈ [3,13]; only σ' = 13 survives (d = 0, R = {v0,r1,r2}); then r1, r2 need ≥ 11 neighbours
 in S each and v0 ≥ 10, total 32 > 2·13 = 26: contradiction.
So **no automorphism of order 11** (with C2/C3/R7: none of order ≥ 11).
**p = 7, a = 3, b = 5.** A fixed w ≠ v0: 13 = 7a_w + deg_F(w) with deg_F ≤ 5: impossible.
**p = 7, a = 2, b = 12.** Fixed w ≠ v0: a_w = 1, deg_F(w) = 6. Parity: Σ f_i = 12 + a_{v0} even ⇒ a_{v0} = 0,
so v0 is adjacent to all of F∖{v0} and to no orbit vertex. Let F_i = fixed vertices adjacent to O_i. If x ∈ O1,
y ∈ O2 are adjacent, w ∈ F1, w' ∈ F2 non-adjacent, then x–w–v0–w'–y–x is an induced C5 (all five chords are
non-edges by the structure). Hence B = ∅, or F1 = ∅, or F2 = ∅, or F1 complete to F2. Complete with both
non-empty: deg_F = 6 including v0 forces |F1|, |F2| ≤ 5, sum ≤ 10 < 12. F1 = ∅: x ∈ O1 needs |C1| + |B| = 13,
so |C1| = 6, |B| = 7, and then y ∈ O2 has degree ≥ 7 + 12 > 13. B = ∅: f1, f2 ≥ 7, sum ≥ 14 > 12. Contradiction.
**p = 7, a = 1, b = 19** is NOT settled by this: O is a 7-module with 20 fixed vertices; needs a search (G[F ∪
{o}] on 21 vertices with o of degree 13 − d, S-vertices of degree 7, R-vertices of degree 13). Order 5:
a = 5 impossible (b = 1); a = 4 forces a_w = 2, deg_F = 3 for all fixed vertices (v0: 2); a ≤ 3 open.
I will write my own search for whatever cases proof.md section 4 claims by computer.

## 19:29 CET — count cross-check agrees; novelty recheck (done 19:24–19:27 CET); faster symmetry breaking

**Counts (no C5 condition, Lemma 6 order, all / twin-free).** Solver counts systems (n,A): = my deviant-12 count
+ my count of systems whose deviant part is a singleton (s = 14 side). Mine: h=5: 32+2 = 34 / 32+2 = 34;
h=6: 228+46 = 274 / 17+17 = 34; h=7: 1978+596 = 2574 / 747+257 = 1004; h=8: 25515+9583 = 35098 /
11108+4548 = 15656; h=9: 618674+263460 = 882134 / 347666+155470 = 503136. **All ten numbers equal the solver's
data/solver_counts_noC5.txt.** (My deviant-14 mode gives the same totals as deviant-12, as R3 predicts.)

**Faster independent run.** `rv_quot2.c` adds a stronger, still independent symmetry breaking (presym=2:
consecutive equal-size parts x−1, x have N(x−1) ∩ [0,x−1) ≥_lex N(x) ∩ [0,x−1); valid because it is the
transposition condition of the lex-maximal column string, see the comment in the file). Validated again by
canonical forms (`data/reviewer/symcheck2.out`, all equal) and by the N = 17..25 calibrations (solutions at k = 9
only). N = 27 relaxed system, twin-free: **zero at k = 11 (2.7 s) and k = 12 (28.6 s)**; k = 13, 14, 15 running
(`data/reviewer/rvquot2_27_k*.out`). So my program alone already gives Theorem B with H = 12.

**Novelty recheck (19:24–19:27 CET, 27 Dec 2026).**
- erdosproblemaday.com/problem/712: 7 submissions (5w7b9e DerFredy; 9rsx87, t6hasp, bw2uyy, pqma4r, j2zuge
  Jugosky; **lz6jgt Daniel Seijo, 27 Dec, new since the scout**: lower bounds on Turán densities t(7,6) ≤ 121/512,
  t(9,8), t(6,5), t(7,4), t(6,4), VERIFIED). Working report /report/712 (Jul 2026): covering-design reduction,
  ex_3(n,K_{n−2}^3), K_4^3 table to n = 9. None mentions T(n,5,3), n = 27, [BdHS], induced 5-cycles or modules.
- GitHub (repo + code search: "T(27,5,3)", 2205.13905, "induced 5-cycles" Turán, "almost 13-regular",
  erdos-712): nothing on n = 27. Repos citing 2205.13905: graph-theory-AI/mathpocalypse-project (registry entry,
  "collected", no report); ieee0824/fmatrix (mentions T(20,5,3) only); **vltanh/network-science-open-questions,
  package turan1941.3-triples** (Dec 2026 draft "Finite savings in Turán systems of triples"): proves
  T(n,5,3) < M(n) for every even n ≥ 4,210,000 and every odd n ≥ 5,000,001, and says the first counterexample is
  undetermined; nothing near n = 27.
- arXiv: **Ma & Zhao, arXiv:2612.29241 (17 Dec 2026), "Turán's conjecture for complete 3-uniform hypergraphs is
  false"**: π(K_k^3) > 1 − 4/(k−1)^2 for all k ≥ 5 (so π(K_5^3) > 3/4). No finite n, no n = 27. Sidorenko's
  later arXiv papers: none on this topic (author query). Search "T(n,5,3)" / "induced 5-cycles": only [BdHS]
  itself; Bodnár–Pikhurko 2602.17412 (clique densities, unrelated to n = 27).
- plasma wiki E0712 (repo state 23 Dec): density problem only; no [BdHS], no n = 27.

**R10 (GAP for the write-up, not for Theorem B) Context after Ma–Zhao.** [BdHS]'s lower bound T(2m+1,5,3) ≥
⌈m(m−2)(2m+1)/6⌉ is conditional on Turán's conjecture T(2m,5,3) = 2·C(m,3), which is now known to fail for
large m (Ma–Zhao asymptotically; vltanh for explicit even n ≥ 4.21·10^6; open for n = 26). So proof.md,
known.md and the Spanish delivery must not say T(27,5,3) ≥ 644 or "T(27,5,3) = M(27) iff ..."; the [BdHS]
three-way alternative in their Section 5 implicitly assumes T(27,5,3) ≥ M(27). Cite Ma–Zhao and say that a
27-graph would give T(27,5,3) ≤ 644, the bound [BdHS] could not reach, with no claim of optimality.

## 19:23 CET — review of proof.md sections 0–3 (Lemmas 1–6, C1–C3) and of the computation behind Theorem B

Independent code (written from the lemma statements, solver code not read): `code/reviewer/`
- `rv_quot.c` (C core): sizes first as a non-increasing partition of N, then labelled quotient A by DFS over
  pairs in row-major order, interval pruning on s_i, incremental induced-C5 pruning, optional twin-free pruning
  (k ≥ 3) and my own symmetry breaking (inside each block of equal sizes, adjacency vectors to the earlier blocks
  lexicographically non-increasing; different from the solver's s_i order). WLOG the deviant vertex has degree 12
  (see R3). Reports the relaxed count (column `c5freeQ` = Lemma 4 (a)–(d) only, no existence facts) and the strict
  one (`SOLUTIONS`, with the five non-existent part types removed).
- `symcheck.py`: validates the pruning: the set of canonical forms (min over permutations inside size blocks) of
  all degree-feasible leaves is identical with and without the symmetry breaking, and with twin-free on equals the
  twin-free subset (N=27 k=4..7; N=13,15,19,21,23,25 at k=5..7; all equal). Output `data/reviewer/symcheck.out`.
- `controls.py` + `rv_graphs.py`: constructs and verifies (degrees + all 5-sets) every part type with n ≤ 26
  (regular and both almost-regular signs); the only ones not constructed are exactly (5,2), (13,6), and the almost
  (7,3), (11,5), (15,7). Rebuilds [BdHS] Lemma 8 (n=19, 23: C5-free, T = M(n) = 200, 380) and Lemma 9 (n=27:
  24×13 + 3×12, C5-free, T = 645). Output `data/reviewer/controls.out`.
- `check712.py`: exact certificate checker for aim (A) (degrees, all 80,730 five-sets directly against the
  triple system, induced-C5 count, |S| = 644, Goodman cross-check). Tested: Lemma 9 graph → 645, FAIL (correct);
  a perturbed graph → 75 bad 5-sets, FAIL; Lemma 8 n=19 graph → PASS.

**Results of my program (relaxed system = Lemma 4 (a)–(d)).**
- N = 27: zero solutions for every k = 2..11 (k ≤ 9 even without the twin-free restriction: no labelled
  degree-feasible quotient with C5-free A exists at all; with induced C5 allowed there are 29,187,889,416 labelled
  degree-feasible (A, composition) pairs at k = 9, so the C5 condition is what kills everything for k ≤ 9).
  k = 12, 13 running (`data/reviewer/rvquot_27_k12.out`, `_k13.out`).
- Calibration: N = 17, 19, 21, 23, 25: zero for k ≤ 8, solutions only at k = 9 (all with the K3×K3 rook
  quotient, the [BdHS] grids; for N = 19, 23 the [BdHS] Lemma 8 grids are among them). N = 5..15 (where the
  graphs cannot exist): zero for all k run. With the solver's own ordering (Lemma 6) applied as a filter I get
  exactly **72** (N=19) and **8** (N=23) ordered solutions at k = 9: same as the solver's numbers.
- Degree-feasible counts WITHOUT the C5 condition, deviant 12 only, solver's Lemma 6 order (for comparison;
  double them if both signs of the deviant are enumerated): k=5: 32, k=6: 228 (twin-free 17), k=7: 1978 (747),
  k=8: 25515 (11108), k=9: 618674 (347666). (`code/reviewer/rv_quot_cnt.c`.)

**R1 (MINOR) Lemma 2.** "otherwise it is ≥ 645" needs Σ_v d(v)(26−d(v)) even (it is, = 2·#mixed); say so.

**R2 (no issue) Lemma 4.** (a)–(c) correct. (d) correct; note d_* ≤ n_*−1 with n_*, d_* odd already forces
d_* ≤ n_*−2 (if d_* = n_*−1 all other vertices of V_* are adjacent to v0 too), so nothing is lost or gained.
Lemma 4 is only a necessary condition, which is all Theorem B needs: right, and it needs no citation at all.

**R3 (MINOR) WLOG on the deviant degree.** Complementation maps a solution (A, n) with deg v0 = 14 to the solution
(Ā, n) with deg v0 = 12 (d̄_i = n_i−1−d_i; parity, ranges, C5-freeness and twin-freeness are preserved). My
program enumerates the deg-12 case only and is equivalent to the solver's ± system for existence. Worth one
sentence in proof.md (it halves the search).

**R4 (no issue) Lemma 5.** Checked: twins i, j in A ⇒ V_i ∪ V_j is a module; minimal-h argument is correct and
covers union/join (h = 2 is impossible outright: a component has ≥ 14 vertices since every degree is ≥ 12, and
likewise in the complement).

**R5 (no issue) Lemma 6.** Correct (s_i is a property of the part, so sorting by (n_i ↓, s_i ↓) is a relabelling).
Implementation cross-checked only through the 72 / 8 calibration counts and the agreement on zero.

**R6 (no issue) C1.** Correct.

**R7 (MINOR) C2.** Correct as written, but it does not need H ≥ 11: for p ∈ {17,19,23} the single orbit O has
|O| = p ≥ 14, so a fixed vertex adjacent to O would have degree ≥ p > 14; hence no fixed vertex sees O, and every
fixed vertex (including v0) has degree ≤ |F|−1 = 26−p ≤ 9 < 12. Contradiction by hand, independent of H.

**R8 (no issue) C3.** Checked every case (two orbits: deg v0 ∈ {0,13,26}; one orbit: both sub-cases v0 ∉ S and
v0 ∈ S close as written; "u ∈ R" holds because S∖{v0} has no neighbour outside O).

**R9 (MINOR) statement.md.** #712 asks for the Turán density, i.e. the limit lim_{n→∞} ex_r(n,K_k^r)/C(n,r);
the line drops "lim". To be checked against the problem page in the novelty recheck.
