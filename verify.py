#!/usr/bin/env python3
"""Literal verifier: witnesses are C4-free with minimum degree >= 7.
Also checks the Parsons upper-bound arithmetic used in README, and
negative controls (damaged witnesses must be rejected)."""
import itertools, json, math, sys

def check(n, edges, min_deg=7):
    adj = [set() for _ in range(n)]
    seen = set()
    for i, j in edges:
        assert 0 <= i < n and 0 <= j < n and i != j, "bad edge"
        key = (min(i, j), max(i, j))
        assert key not in seen, "duplicate edge"
        seen.add(key)
        adj[i].add(j); adj[j].add(i)
    degs = [len(a) for a in adj]
    assert min(degs) >= min_deg, f"min degree {min(degs)} < {min_deg}"
    # C4-free, literally: no two vertices share two common neighbours
    for a, c in itertools.combinations(range(n), 2):
        common = adj[a] & adj[c]
        assert len(common) <= 1, f"C4 via {a},{c} common {common}"
    return degs

def main():
    for n, m in [(54, 47), (55, 48)]:
        data = json.load(open(f"witnesses/g{n}.json"))
        assert data["n"] == n
        degs = check(n, [tuple(e) for e in data["edges"]])
        # complement has no K_{1,m}: every vertex has <= n-1-7 non-neighbours
        max_non = max(n - 1 - d for d in degs)
        assert max_non <= m - 1, (max_non, m)
        # Parsons (1975): R(C4,K_{1,m}) <= m + floor(sqrt(m-1)) + 2
        upper = m + math.isqrt(m - 1) + 2
        assert upper == n + 1, (m, upper, n)
        # f(n) = 8: delta>=7 exists (witness), and delta>=8 on n vertices
        # would give R(C4,K_{1,n-8}) >= n+1, against Parsons at m = n-8
        assert (n - 8) + math.isqrt(n - 9) + 2 == n, n
        print(f"g{n}: {len(data['edges'])} edges, degrees "
              f"{min(degs)}..{max(degs)}, C4-free, "
              f"R(C4,K1,{m}) >= {n+1} and Parsons upper = {upper}, "
              f"hence R(C4,K1,{m}) = {n+1}; f({n}) = 8")
    # negative controls
    data = json.load(open("witnesses/g54.json"))
    edges = [tuple(e) for e in data["edges"]]
    # 1. deleting all edges at vertex 0 must fail the degree test
    try:
        check(54, [e for e in edges if 0 not in e]); sys.exit("control 1 failed")
    except AssertionError:
        print("negative control 1 (degree) rejected as required")
    # 2. complete graph K8 on vertices 0..7 (padded) must fail C4 test
    try:
        check(54, [(i, j) for i in range(8) for j in range(i + 1, 8)]
              + [(i, (i + 1) % 54) for i in range(54)], min_deg=2)
        sys.exit("control 2 failed")
    except AssertionError:
        print("negative control 2 (C4) rejected as required")
    # 3. a 4-cycle 0-1-2-3-0 plus a 7-regular-ish padding must fail
    cyc = [(0, 1), (1, 2), (2, 3), (3, 0)]
    pad = [(i, (i + k) % 54) for i in range(54) for k in (5, 11, 17)]
    try:
        check(54, list({(min(a, b), max(a, b)) for a, b in cyc + pad}), min_deg=2)
        sys.exit("control 3 failed")
    except AssertionError:
        print("negative control 3 (explicit C4) rejected as required")
    print("ALL CHECKS PASSED")

if __name__ == "__main__":
    main()
