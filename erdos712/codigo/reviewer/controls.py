#!/usr/bin/env python3
"""Reviewer controls (TEAM-712):
 1. Build every part type (n<=26) constructively and verify degrees + no induced C5:
    regular (n,d) and 'minus' almost-regular ((n,d)) = n-1 vertices of degree d, one of degree d-1.
    Print the list of (n,d) that are NOT constructed (must be exactly the claimed non-existent ones
    plus parity/range-impossible ones).
 2. Paper's explicit graphs: Lemma 8 for m=9 (n=19), m=11 (n=23); Lemma 9 (n=27, 645);
    check degrees, induced C5 = 0, triangles+anti-triangles vs M(n).
 3. Write the n=27 Lemma 9 graph to data/reviewer/lemma9_645.txt for the checker.
"""
import os
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rv_graphs import (reg, almost_minus, almost_plus, degrees, is_simple, induced_c5_count,
                       tri_antitri, goodman_M, grid)

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "data", "reviewer")


def verify_part(g, n, d, kind):
    if g is None:
        return None
    assert len(g) == n and is_simple(g), (n, d, kind)
    ds = sorted(degrees(g))
    if kind == "reg":
        want = [d] * n
    elif kind == "minus":
        want = sorted([d] * (n - 1) + [d - 1])
    else:
        want = sorted([d] * (n - 1) + [d + 1])
    assert ds == want, (n, d, kind, ds)
    assert induced_c5_count(g, stop_at=1) == 0, (n, d, kind, "has C5")
    return True


def main():
    missing = {"reg": [], "minus": [], "plus": []}
    for n in range(1, 27):
        for d in range(0, n):
            if (n * d) % 2 == 0:
                if verify_part(reg(n, d), n, d, "reg") is None:
                    missing["reg"].append((n, d))
            if n % 2 == 1 and d % 2 == 1:
                if not (n == 1 and d == 1) and d > n - 2:
                    continue  # impossible by range
                if verify_part(almost_minus(n, d), n, d, "minus") is None:
                    missing["minus"].append((n, d))
                if n >= 3 and d <= n - 2:
                    if verify_part(almost_plus(n, d), n, d, "plus") is None:
                        missing["plus"].append((n, d))
    print("All parity/range-possible part types with n<=26 were constructed and verified C5-free, except:")
    for k, v in missing.items():
        print("  ", k, v)

    # Paper controls
    for name, n, g in [
        ("Lemma 8 m=9 (n=19)", 19, almost_minus(19, 9)),
        ("Lemma 8 m=11 (n=23)", 23, almost_minus(23, 11)),
    ]:
        ds = degrees(g)
        print(name, "n=%d" % len(g), "deg hist", {x: ds.count(x) for x in sorted(set(ds))},
              "C5 =", induced_c5_count(g), "T =", tri_antitri(g), "M(n) =", goodman_M(n))
    from rv_graphs import reg as R
    parts = [R(4, 0), R(4, 0), R(4, 0), R(3, 2), R(2, 1), R(2, 1), R(2, 0), R(3, 2), R(3, 2)]
    g = grid(parts)
    ds = degrees(g)
    print("Lemma 9 (n=27)", "deg hist", {x: ds.count(x) for x in sorted(set(ds))},
          "C5 =", induced_c5_count(g), "T =", tri_antitri(g), "M(27) =", goodman_M(27))
    os.makedirs(OUT, exist_ok=True)
    with open(os.path.join(OUT, "lemma9_645.txt"), "w") as f:
        f.write("# Bluskov-de Heer-Sidorenko Lemma 9 grid graph, 27 vertices, 645 triples\n")
        for v in range(27):
            f.write("".join("1" if g[v] >> u & 1 else "0" for u in range(27)) + "\n")
    g19 = almost_minus(19, 9)
    with open(os.path.join(OUT, "lemma8_n19.txt"), "w") as f:
        for v in range(19):
            f.write("".join("1" if g19[v] >> u & 1 else "0" for u in range(19)) + "\n")


if __name__ == "__main__":
    main()
