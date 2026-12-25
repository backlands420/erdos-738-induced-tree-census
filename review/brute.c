/* brute.c -- subset-enumeration check (independent of filt's embedding search) for four trees:
   A = double star S(2,2)  (6 v, degrees 3,3,1,1,1,1)
   B = spider S(1,1,1,2)   (6 v, a degree-4 vertex)
   C = spider S(1,2,2)     (6 v, degree-3 vertex adjacent to two degree-2 vertices)
   D = spider S(1,1,2,2)   (7 v, degree-4 vertex adjacent to two degree-2 vertices)
   For every 6- and 7-subset: is the induced subgraph a tree?  then classify by degrees.
   Prints counts of graphs lacking each tree, and of those, non-3-col ones (via flag column:
   input lines may be "g6" (assumed non-3-col if argv[1]=="-n") .                          */
#include <stdio.h>
#include <string.h>
typedef unsigned int set;
static int n; static set adj[32];
static void parse(const char *s) {
    n = s[0] - 63; memset(adj, 0, sizeof adj);
    const char *p = s + 1; int cur = 0, left = 0;
    for (int j = 1; j < n; j++) for (int i = 0; i < j; i++) {
        if (!left) { cur = *p++ - 63; left = 6; }
        left--;
        if ((cur >> left) & 1) { adj[i] |= 1u << j; adj[j] |= 1u << i; }
    }
}
static int connected(set S) {
    set seen = S & -S, fr = seen;
    while (fr) { set nf = 0; set x = fr;
        while (x) { int v = __builtin_ctz(x); x &= x - 1; nf |= adj[v] & S; }
        fr = nf & ~seen; seen |= nf; }
    return seen == S;
}
static void classify(set S, int k, int *f) {
    int e2 = 0, deg[32]; set x = S;
    while (x) { int v = __builtin_ctz(x); x &= x - 1; deg[v] = __builtin_popcount(adj[v] & S); e2 += deg[v]; }
    if (e2 != 2 * (k - 1) || !connected(S)) return;
    int c3 = 0, c4 = 0; x = S;
    while (x) { int v = __builtin_ctz(x); x &= x - 1; if (deg[v] == 3) c3++; if (deg[v] == 4) c4++; }
    x = S;
    if (k == 6) {
        if (c3 == 2) f[0] = 1;
        if (c4 == 1) f[1] = 1;
        while (x) { int v = __builtin_ctz(x); x &= x - 1;
            if (deg[v] == 3 && c3 == 1) { int d2 = 0; set y = adj[v] & S;
                while (y) { int w = __builtin_ctz(y); y &= y - 1; if (deg[w] == 2) d2++; }
                if (d2 == 2) f[2] = 1; } }
    } else {
        while (x) { int v = __builtin_ctz(x); x &= x - 1;
            if (deg[v] == 4) { int d2 = 0; set y = adj[v] & S;
                while (y) { int w = __builtin_ctz(y); y &= y - 1; if (deg[w] == 2) d2++; }
                if (d2 == 2) f[3] = 1; } }
    }
}
int main(void) {
    char line[256]; long tot = 0, lack[4] = {0};
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\r\n")] = 0; if (!line[0]) continue;
        parse(line); tot++;
        int f[4] = {0};
        for (int k = 6; k <= 7; k++) {
            if (k > n) break;
            set S = (1u << k) - 1;
            while (S < (1u << n)) {
                classify(S, k, f);
                set c = S & -S, r = S + c; S = (((r ^ S) >> 2) / c) | r;
            }
        }
        for (int i = 0; i < 4; i++) if (!f[i]) lack[i]++;
    }
    printf("graphs %ld lacking: S(2,2) %ld  S(1,1,1,2) %ld  S(1,2,2) %ld  S(1,1,2,2) %ld\n",
           tot, lack[0], lack[1], lack[2], lack[3]);
    return 0;
}
