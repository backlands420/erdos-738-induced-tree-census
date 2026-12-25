/* filt.c -- independent filter for the Erdos #738 referee check.
   Reads graph6 (n<=16) on stdin.  Reports:
     total, non-3-colourable, 4-vertex-critical among those,
     #graphs with no induced S(1,1,2,2) / of those non-3-col,
     #graphs with no induced double star S(2,2) / of those non-3-col,
     and for each of the 40 trees (6..8 vertices): #non-3-col graphs with no induced T,
     plus the first such graph (witness).
   Non-3-colourable graphs are written in graph6 to argv[1] (if given).            */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "trees.h"

typedef unsigned int set;
static int n;
static set adj[32];

static int parse_g6(const char *s) {
    n = s[0] - 63;
    if (n < 1 || n > 30) return 0;
    memset(adj, 0, sizeof adj);
    int bit = 0; const char *p = s + 1; int cur = 0, left = 0;
    for (int j = 1; j < n; j++)
        for (int i = 0; i < j; i++) {
            if (left == 0) { cur = *p++ - 63; left = 6; }
            left--;
            if ((cur >> left) & 1) { adj[i] |= 1u << j; adj[j] |= 1u << i; }
            bit++;
        }
    return 1;
}

/* ---------- 3-colouring: plain backtracking over a fixed vertex order -------- */
static int ord[32], nord;
static set cls[3];
static int col_rec(int k, int used) {
    if (k == nord) return 1;
    int v = ord[k];
    /* first-use symmetry breaking: colour c allowed only if c <= used (number of colours used so far) */
    int lim = used < 3 ? used + 1 : 3;
    for (int c = 0; c < lim; c++) {
        if (cls[c] & adj[v]) continue;
        cls[c] |= 1u << v;
        if (col_rec(k + 1, c == used ? used + 1 : used)) { cls[c] &= ~(1u << v); return 1; }
        cls[c] &= ~(1u << v);
    }
    return 0;
}
/* is G[mask] 3-colourable?  order: greedy "most already-ordered neighbours" (BFS-like) */
static int is3col(set mask) {
    nord = 0; set rem = mask, done = 0;
    while (rem) {
        int best = -1, bs = -1;
        for (int v = 0; v < n; v++) if (rem >> v & 1) {
            int s = __builtin_popcount(adj[v] & done) * 64 + __builtin_popcount(adj[v] & mask);
            if (s > bs) { bs = s; best = v; }
        }
        ord[nord++] = best; rem &= ~(1u << best); done |= 1u << best;
    }
    cls[0] = cls[1] = cls[2] = 0;
    return col_rec(0, 0);
}

/* ---------- induced tree search ---------- */
static int tk; static const int *tp; static int mp[8];
static int emb_rec(int i, set used) {
    if (i == tk) return 1;
    int pv = mp[tp[i]];
    set others = used & ~(1u << pv);
    set cand = adj[pv] & ~used;
    while (cand) {
        int w = __builtin_ctz(cand); cand &= cand - 1;
        if (adj[w] & others) continue;            /* w must be adjacent to no other image */
        mp[i] = w;
        if (emb_rec(i + 1, used | 1u << w)) return 1;
    }
    return 0;
}
static int has_induced(int t) {
    tk = TN[t]; tp = TPAR[t];
    for (int r = 0; r < n; r++) { mp[0] = r; if (emb_rec(1, 1u << r)) return 1; }
    return 0;
}

int main(int argc, char **argv) {
    int verbose = argc > 1 && !strcmp(argv[1], "-v");
    FILE *out = (argc > 1 && !verbose) ? fopen(argv[1], "w") : NULL;
    int T1122 = -1, T22 = -1;
    for (int t = 0; t < NTREES; t++) {
        if (!strcmp(TDESC[t], "spider S(1,1,2,2)")) T1122 = t;
        if (!strncmp(TDESC[t], "caterpillar spine=2 leaves-per-spine-vertex=[2, 2]", 50)) T22 = t;
    }
    if (T1122 < 0 || T22 < 0) { fprintf(stderr, "tree lookup failed\n"); return 1; }
    static char line[256];
    long long tot = 0, non3 = 0, crit = 0, no1122 = 0, no1122n = 0, no22 = 0, no22n = 0;
    long long lack[NTREES] = {0}; static char wit[NTREES][64];
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\r\n")] = 0;
        if (!parse_g6(line)) continue;
        tot++;
        set all = (n == 32) ? ~0u : ((1u << n) - 1);
        int c3 = is3col(all);
        int a = has_induced(T1122), b = has_induced(T22);
        if (verbose) {
            int cr = -1;
            if (!c3) { cr = 1; for (int v = 0; v < n && cr; v++) if (!is3col(all & ~(1u << v))) cr = 0; }
            printf("%s %d %d ", line, c3, cr);
            for (int t = 0; t < NTREES; t++) putchar('0' + has_induced(t));
            putchar('\n'); continue;
        }
        if (!a) { no1122++; if (!c3) no1122n++; }
        if (!b) { no22++; if (!c3) no22n++; }
        if (c3) continue;
        non3++;
        if (out) fprintf(out, "%s\n", line);
        int cr = 1;
        for (int v = 0; v < n && cr; v++) if (!is3col(all & ~(1u << v))) cr = 0;
        crit += cr;
        for (int t = 0; t < NTREES; t++)
            if (!has_induced(t)) { if (!lack[t]) strcpy(wit[t], line); lack[t]++; }
    }
    printf("total %lld\nnon3col %lld\ncritical %lld\n", tot, non3, crit);
    printf("no_S1122 %lld non3col_among %lld\n", no1122, no1122n);
    printf("no_S22 %lld non3col_among %lld\n", no22, no22n);
    for (int t = 0; t < NTREES; t++)
        printf("tree %d [%s] non3col_without %lld witness %s\n", t, TDESC[t], lack[t], lack[t] ? wit[t] : "-");
    if (out) fclose(out);
    return 0;
}
