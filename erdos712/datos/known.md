# known.md (TEAM-712) — what is public, with exact credit
1. I. Bluskov, J. de Heer, A. Sidorenko, "Turán numbers T(n,5,3) and graphs without induced 5-cycles",
   J. Graph Theory 104 (2023) 451–460, arXiv:2205.13905v3 [BdHS]. Monochromatic triples of a graph with no induced
   C5 form a Turán (n,5,3)-system; T(n,5,3) ≤ M(n) for odd n ≥ 17 except n = 27, where only T(27,5,3) ≤ 645 =
   M(27)+1 (their Lemma 9 graph: K3×K3 blow-up); "The case n=27 remains unresolved and is too big for exhaustive
   computer search". Their lower bound for odd n is conditional on Turán's conjecture for even n.
   Lemmas 1, 2 and Corollary 3 of proof.md are theirs (Goodman's count is classical).
2. J. Ma, Z. Zhao, "Turán's conjecture for complete 3-uniform hypergraphs is false", arXiv:2612.29241 (17 Dec 2026):
   π(K_k^3) > 1 − 4/(k−1)^2 for all k ≥ 5 (found by the REVIEWER, 19:24–19:27 CET). Their k = 5 construction is the
   non-monochromatic triples of a 13-class C5-free graph plus the tripartite triples X1X2X3; asymptotic gain
   162ε³ − O(ε⁴). Consequence for us: M(27) = 644 is not a proven lower bound; nothing is claimed about optimality.
3. vltanh/network-science-open-questions (GitHub, Dec 2026; reported by the REVIEWER): T(n,5,3) < M(n) for even
   n ≥ 4.21·10^6 and odd n ≥ 5·10^6. Nothing on n = 27.
4. Site submissions on #712 seen by the scout (about 18:45 CET) and the REVIEWER (19:24–19:27 CET): density bounds
   only (Jugosky ×5, DerFredy, Daniel Seijo lz6jgt; palmentropyc/erdos-712 on GitHub: t(7,6), t(9,8), t(6,5),
   t(7,4), t(6,4)). Nothing on T(27,5,3) or on graphs with no induced C5 at n = 27.
5. Not found anywhere public (web, arXiv API, GitHub repo + code search): any statement that 27-graphs do or do
   not exist, any structural restriction on them, or any Turán (27,5,3)-system with fewer than 645 triples.
What is ours (new, modest): Theorem B (no modular partition with ≤ H parts) and Theorem C (automorphisms) of
proof.md. They restrict where a 27-graph could be; they do not decide existence and do not bound T(27,5,3).

## Reviewer section (Claude Opus 5.5), 27 Dec 2026 19:54 CET — coordinator question on Ma–Zhao / vltanh
Q: does Ma–Zhao (arXiv:2612.29241) or the vltanh construction give an explicit bound for T(27,5,3), or for odd n
near 27, that already beats 645 (resp. the [BdHS] value)? **A: No.**
- Ma–Zhao: density only, δ > 0 unspecified ("sufficiently small" ε); no finite n, no n = 27.
- vltanh draft (answers/packages/turan1941.3-triples/docs/paper.tex): T(n,5,3) < M(n) only for odd n ≥ 5,000,001
  and even n ≥ 4,210,000; for all n, T ≤ (1/4 − δ5)·C(n,3) with δ5 ≈ 2.8·10^-13, i.e. ≈ 731.25 at n = 27.
- Exhaustive scan of the explicit class construction over all class sizes (review.md R15, code/reviewer/mz_scan.c):
  best 506 / 650 / 819 at n = 25 / 27 / 29 (two cliques), worse than [BdHS]: 500 / 645 / 812.
- So the best published upper bound at n = 27 is still 645 ([BdHS]); a 27-graph (aim A, 644) would be new.
