#!/bin/sh
set -e
cd "$(dirname "$0")"
python3 verify.py
cc -O2 -o /tmp/verify2_85 verify2.c
for n in 54 55; do
  python3 -c "
import json,sys
d=json.load(open('witnesses/g$n.json'))
print(d['n'],len(d['edges']))
for i,j in d['edges']: print(i,j)
" | /tmp/verify2_85
done
# negative control for verify2: a 4-cycle with degree padding must FAIL
python3 - <<'PY' | /tmp/verify2_85 && { echo "verify2 negative control FAILED"; exit 1; } || echo "verify2 negative control rejected as required"
edges=set()
for a,b in [(0,1),(1,2),(2,3),(3,0)]:
    edges.add((min(a,b),max(a,b)))
for i in range(54):
    for k in (5,11,17,23):
        a,b=i,(i+k)%54
        edges.add((min(a,b),max(a,b)))
print(54,len(edges))
for i,j in sorted(edges): print(i,j)
PY
echo "run_tests: ALL PASS"
