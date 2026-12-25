#!/usr/bin/env python3
"""Generate all non-isomorphic trees on 6,7,8 vertices via Pruefer sequences,
canonicalise via centre-rooted AHU strings, emit trees.h with BFS parent arrays."""
import itertools, sys

def prufer_to_edges(seq, n):
    deg = [1]*n
    for x in seq: deg[x] += 1
    edges = []
    for x in seq:
        for leaf in range(n):
            if deg[leaf] == 1:
                edges.append((leaf, x)); deg[leaf] -= 1; deg[x] -= 1; break
    u, v = [i for i in range(n) if deg[i] == 1]
    edges.append((u, v))
    return edges

def adj_of(edges, n):
    A = [[] for _ in range(n)]
    for a, b in edges: A[a].append(b); A[b].append(a)
    return A

def centres(A):
    n = len(A); deg = [len(x) for x in A]; rem = n
    layer = [i for i in range(n) if deg[i] <= 1]; alive = [True]*n
    while rem > 2:
        nxt = []
        for v in layer:
            alive[v] = False; rem -= 1
            for w in A[v]:
                if alive[w]:
                    deg[w] -= 1
                    if deg[w] == 1: nxt.append(w)
        layer = nxt
    return [i for i in range(n) if alive[i]]

def ahu(A, v, p):
    return "(" + "".join(sorted(ahu(A, w, v) for w in A[v] if w != p)) + ")"

def canon(A):
    return min(ahu(A, c, -1) for c in centres(A))

def describe(A):
    n = len(A); deg = [len(x) for x in A]
    big = [v for v in range(n) if deg[v] >= 3]
    if not big: return "path P%d" % n
    if len(big) == 1:
        c = big[0]; arms = []
        for w in A[c]:
            L, prev, cur = 1, c, w
            while deg[cur] == 2:
                nx = [x for x in A[cur] if x != prev][0]; prev, cur = cur, nx; L += 1
            arms.append(L)
        arms.sort()
        if all(a == 1 for a in arms): return "star K1,%d" % len(arms)
        return "spider S(%s)" % ",".join(map(str, arms))
    # caterpillar check: removing leaves gives a path
    inner = [v for v in range(n) if deg[v] > 1]
    sub = {v: [w for w in A[v] if deg[w] > 1] for v in inner}
    if all(len(sub[v]) <= 2 for v in inner):
        # order spine
        ends = [v for v in inner if len(sub[v]) <= 1]
        start = ends[0]; spine = [start]; prev = -1; cur = start
        while True:
            nx = [w for w in sub[cur] if w != prev]
            if not nx: break
            prev, cur = cur, nx[0]; spine.append(cur)
        leaves = [deg[v] - len(sub[v]) for v in spine]
        if leaves[::-1] < leaves: leaves = leaves[::-1]
        s = "caterpillar spine=%d leaves-per-spine-vertex=%s" % (len(spine), leaves)
        if len(spine) == 2: s += " (double star S(%d,%d))" % tuple(sorted([leaves[0], leaves[1]]))
        return s
    return "tree"

def bfs_order(A, root):
    order = [root]; par = {root: -1}; i = 0
    while i < len(order):
        v = order[i]; i += 1
        for w in sorted(A[v]):
            if w not in par: par[w] = v; order.append(w)
    pos = {v: k for k, v in enumerate(order)}
    return [(-1 if par[v] < 0 else pos[par[v]]) for v in order], order

trees = []
for n in (6, 7, 8):
    seen = {}
    for seq in itertools.product(range(n), repeat=n-2):
        e = prufer_to_edges(seq, n); A = adj_of(e, n); c = canon(A)
        if c not in seen: seen[c] = (e, A)
    lst = sorted(seen.items(), key=lambda kv: (describe(kv[1][1]), kv[0]))
    print("n=%d: %d trees" % (n, len(lst)), file=sys.stderr)
    for c, (e, A) in lst:
        root = centres(A)[0]
        par, order = bfs_order(A, root)
        pos = {v: k for k, v in enumerate(order)}
        edges = sorted(tuple(sorted((pos[a], pos[b]))) for a, b in e)
        trees.append((n, par, describe(A), c, edges))

with open("/root/w/rev738/trees.h", "w") as f:
    f.write("#define NTREES %d\n" % len(trees))
    f.write("static const int TN[NTREES]={%s};\n" % ",".join(str(t[0]) for t in trees))
    f.write("static const int TPAR[NTREES][8]={%s};\n" % ",".join(
        "{" + ",".join(map(str, t[1] + [0]*(8-len(t[1])))) + "}" for t in trees))
    f.write("static const char *TDESC[NTREES]={%s};\n" % ",".join('"%s"' % t[2] for t in trees))
with open("/root/w/rev738/trees.txt", "w") as f:
    for i, t in enumerate(trees):
        f.write("%d\tn=%d\t%s\tedges=%s\tAHU=%s\n" % (i, t[0], t[2], t[4], t[3]))
