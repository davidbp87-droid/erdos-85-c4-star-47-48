# Novelty check, 2026-12-30 (before computing and refreshed before publishing)

Claim checked: exact values R(C4, K_{1,47}) = 55 and R(C4, K_{1,48}) = 56
via C4-free minimum-degree-7 graphs on 54 and 55 vertices, for Erdős
#85 (no prize, open in teorth database, OEIS A006672) / #552 ($100 for
the general question).

- OEIS A006672: entry read in full including LINKS (Parsons 1975/1976,
  Radziszowski DS1 revision #18 (2026) Table IVa, Burr–Erdős–Faudree–
  Rousseau–Schelp). Terms stop at m = 38 (last term 45). No b-file was
  located by search (gap: b-file not inspected directly).
- Erdős Problem a Day, December 2026 submissions on #85: density
  result (Seijo, VERIFIED 2026-12-27), conditional lemmas at k = 9 /
  81 vertices (Pascual, VERIFIED 2026-12-26) — no R(C4, K_{1,47/48})
  value. On #552: R(C4, K_{1,39}) = 46 candidate audit, n = 146/199
  partials (PARTIAL 2026-12-27) — no 47/48 value found.
- Literature/web: Boza (arXiv:2409.12770) determines values for
  m <= 38 and leaves m = 42, 44, 46 undecided (June 2026 version, as
  reported by Gonzalez-Nicolas); Niedbala Giraudin (arXiv:2611.00091)
  records s(m) known for m <= 38, s(40) = 47, s(41) = 49, and proves
  s(42) = 49; Gonzalez-Nicolas (Dec 2026, Zenodo 25507798) proves
  s(46) = 54 and explicitly leaves the 51-vertex case (m = 44) open;
  Jain (Zenodo 24768979, Dec 2026) searched 51 and 53 vertices without
  success. Searches for "R(C4, K1,47)", "R(C4, K1,48)", "54/55 vertices
  minimum degree 7 C4-free" found no earlier value or witness.
- Zenodo API and DataCite API queries for Erdős #85 / C4-star Ramsey
  (2026-12-30): no record of the 47/48 values (DataCite exact query
  total 0; Zenodo hits were unrelated or the known deposits above).
  Gap: metadata search only, not full-text.
- teorth/erdosproblems data/problems.yaml (read 2026-12-30): #85 open,
  no prize, OEIS A006672; #552 open, $100, OEIS A006672. The database
  is frozen in places (wiki no longer updated since 2026-06-30), so
  this is weak evidence only.
- GitHub repository search for erdos-85: no repository claiming the
  47/48 values (code search not exhaustive — gap).
- erdosproblems.com forum threads for #85/#552 were not read (site
  excludes AI agents) — gap.

Negative searches do not establish priority. If an earlier source for
either value exists, this package should be read as an independent
explicit witness, and the earlier source cited instead.
