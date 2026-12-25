#!/usr/bin/env python3
"""Brute-force reference: 3-colourability by exhaustive 3^n (with vertex0=colour0),
criticality, and induced trees by checking every k-subset (induced subgraph is a tree
with matching AHU canonical form).  Compares with `filt -v` output read on stdin."""
import sys, itertools
sys.path.insert(0, '/root/w/rev738')

def parse_g6(s):
    n = ord(s[0]) - 63; A = [set() for _ in range(n)]
    bits = []
    for ch in s[1:]:
        x = ord(ch) - 63
        bits += [(x >> (5 - k)) & 1 for k in range(6)]
    b = 0
    for j in range(1, n):
        for i in range(j):
            if bits[b]: A[i].add(j); A[j].add(i)
            b += 1
    return n, A

def col3(n, A, verts):
    verts = list(verts)
    if not verts: return True
    for assign in itertools.product(range(3), repeat=len(verts) - 1):
        c = dict(zip(verts, (0,) + assign))
        if all(c[u] != c[w] for u in verts for w in A[u] if w in c): return True
    return False

def ahu(A, v, p, S):
    return "(" + "".join(sorted(ahu(A, w, v, S) for w in A[v] if w != p and w in S)) + ")"

def canon_sub(A, S):
    S = set(S); k = len(S)
    m = sum(len(A[v] & S) for v in S) // 2
    if m != k - 1: return None
    # connected?
    st = [next(iter(S))]; seen = {st[0]}
    while st:
        v = st.pop()
        for w in A[v] & S:
            if w not in seen: seen.add(w); st.append(w)
    if len(seen) != k: return None
    # centres
    deg = {v: len(A[v] & S) for v in S}; alive = set(S)
    layer = [v for v in S if deg[v] <= 1]
    while len(alive) > 2:
        nxt = []
        for v in layer:
            alive.discard(v)
            for w in A[v] & S:
                if w in alive:
                    deg[w] -= 1
                    if deg[w] == 1: nxt.append(w)
        layer = nxt
    return min(ahu(A, c, -1, S) for c in alive)

trees = [l.split('\t') for l in open('/root/w/rev738/trees.txt')]
tcanon = [t[4].strip()[4:] for t in trees]
tn = [int(t[1][2:]) for t in trees]

bad = 0; cnt = 0
for line in sys.stdin:
    f = line.split()
    if len(f) != 4 or f[0] in ("tree","total","non3col","critical","no_S1122","no_S22"): continue
    g, c3, cr, bitsC = f
    n, A = parse_g6(g)
    rc3 = col3(n, A, range(n))
    rcr = -1
    if not rc3:
        rcr = int(all(col3(n, A, [u for u in range(n) if u != v]) for v in range(n)))
    present = {}
    for k in (6, 7, 8):
        cs = set()
        for S in itertools.combinations(range(n), k):
            c = canon_sub(A, S)
            if c: cs.add(c)
        present[k] = cs
    rbits = "".join('1' if tcanon[i] in present[tn[i]] else '0' for i in range(len(trees)))
    cnt += 1
    if int(c3) != rc3 or int(cr) != rcr or rbits != bitsC:
        bad += 1; print("MISMATCH", g, c3, rc3, cr, rcr, bitsC, rbits)
print("checked", cnt, "mismatches", bad)
