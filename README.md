# Erdős #85 (and #552): R(C4, K1,47) = 55 and R(C4, K1,48) = 56

**Author:** David Balsa <davidbp87@gmail.com> (consent to publish: yes).
**AI disclosure:** produced by Muse (Meta) Spark 1.3; David authorised the
work and did not personally check the mathematics. No peer review.

## Statement

Erdős Problem #85: let f(n) be the least d such that every graph on n
vertices with minimum degree at least d contains a 4-cycle C4. Is f
eventually non-decreasing? Equivalently (Problem #552), determine the
Ramsey number R(C4, K_{1,m}): the least N such that every graph on N
vertices contains a C4 or its complement contains a star K_{1,m}, i.e.
some vertex has at least m non-neighbours. A C4-free graph on N vertices
with minimum degree at least N-m shows R(C4, K_{1,m}) >= N+1.

This package does **not** solve #85 or #552. It gives two finite exact
values. #85 carries no prize in the teorth database; #552 carries a $100
prize for the general question, which two finite values do not settle,
so nothing here is prize-eligible.

## Result

Explicit C4-free graphs (edge lists in `witnesses/`):

- `g54.json`: 54 vertices, 193 edges, degrees 7..8, no C4.
- `g55.json`: 55 vertices, 197 edges, degrees 7..8, no C4.

Hence R(C4, K_{1,47}) >= 55 and R(C4, K_{1,48}) >= 56. Parsons (1975)
proved R(C4, K_{1,m}) <= m + floor(sqrt(m-1)) + 2 for all m >= 2; at
m = 47 this is 47 + 6 + 2 = 55 and at m = 48 it is 48 + 6 + 2 = 56.
Therefore

    R(C4, K_{1,47}) = 55,   R(C4, K_{1,48}) = 56.

In #85 notation f(54) = f(55) = 8: the witnesses give f >= 8, and a
C4-free graph on n vertices with minimum degree at least 8 would give
R(C4, K_{1,n-8}) >= n+1, contradicting Parsons at m = n-8
(46 + 6 + 2 = 54 and 47 + 6 + 2 = 55 respectively).

Context: exact values were known for m <= 38 (OEIS A006672; Boza 2026),
m = 40 (Zhang–Chen–Cheng 2017), m = 41, 42 (Walters et al., Oct 2026)
and m = 46 (Gonzalez-Nicolas, Dec 2026, Zenodo 10.5281/zenodo.25507798,
a 53-vertex witness). The cases m = 44 and m = 45 (C4-free graphs with
minimum degree 7 on 51 and 52 vertices) remain undecided here; our
search did not find such graphs and does not claim they do not exist.
No priority is claimed beyond the novelty check in `NOVELTY.md`
(negative searches are not proof of priority).

## How the witnesses were found

Simulated annealing (`search/anneal2.c`, run with `nice -n 10`) starting
from vertex-deleted Erdős–Rényi polarity graphs ER_7 (points of
PG(2,7), adjacency by orthogonality), with penalty
10 * sum_v max(0, 7 - deg v) + 3 * sum_{pairs} C(common neighbours, 2),
focused proposals at deficient vertices and at edges of a random C4.
The published witnesses are the seed-11 runs at N = 54 and N = 55
(6,000,000 steps each). The search is heuristic; the result rests only
on the explicit edge lists.

## Verification

    ./run_tests.sh

- `verify.py`: literal check (degrees, no pair of vertices with two
  common neighbours), the Parsons arithmetic, and three negative
  controls that must be rejected.
- `verify2.c`: independent second implementation (neighbour-pair
  centre counting), plus its own negative control.
- `SHA256SUMS`: hashes of all files.

## References

- T. D. Parsons, Ramsey graphs and block designs I, Trans. Amer. Math.
  Soc. 209 (1975), 33–44. (Upper bound used above, as quoted in Boza
  and in Niedbala Giraudin, arXiv:2611.00091.)
- L. Boza, Exact values and bounds for Ramsey numbers of C4 versus a
  star graph, arXiv:2409.12770 (2026 version).
- OEIS A006672 (values of R(C4, K_{1,m}) for m <= 38).
- R. Gonzalez-Nicolas, R(C4, K_{1,46}) = 54, Dec 2026,
  doi:10.5281/zenodo.25507798.
- D. Niedbala Giraudin, Every C4-free graph on 49 vertices has a vertex
  of degree at most 6, arXiv:2611.00091 (f(48) = 8, f(49) = 7,
  f(50) = 8; R(C4, K_{1,41}) = R(C4, K_{1,42}) = 49).
