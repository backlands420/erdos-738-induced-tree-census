/* cert.c -- second, algorithmically different 3-colourability test:
   G[mask] is 3-colourable iff some independent set I of G[mask] has G[mask]-I bipartite.
   Reads graph6 on stdin; prints #graphs, #non-3-col, #4-vertex-critical. */
#include <stdio.h>
#include <string.h>
typedef unsigned int set;
static int n; static set adj[32];
static int parse(const char *s) {
    n = s[0] - 63; memset(adj, 0, sizeof adj);
    const char *p = s + 1; int cur = 0, left = 0;
    for (int j = 1; j < n; j++) for (int i = 0; i < j; i++) {
        if (!left) { cur = *p++ - 63; left = 6; }
        left--;
        if ((cur >> left) & 1) { adj[i] |= 1u << j; adj[j] |= 1u << i; }
    }
    return n;
}
static int bip(set m) {
    int side[32]; set seen = 0;
    while (m & ~seen) {
        int s = __builtin_ctz(m & ~seen); int q[32], h = 0, t = 0;
        q[t++] = s; seen |= 1u << s; side[s] = 0;
        while (h < t) { int v = q[h++]; set nb = adj[v] & m;
            while (nb) { int w = __builtin_ctz(nb); nb &= nb - 1;
                if (seen >> w & 1) { if (side[w] == side[v]) return 0; }
                else { seen |= 1u << w; side[w] = 1 - side[v]; q[t++] = w; } } }
    }
    return 1;
}
static int c3(set m) {
    /* enumerate all subsets I of m */
    for (set I = m;; I = (I - 1) & m) {
        int ind = 1; set x = I;
        while (x) { int v = __builtin_ctz(x); x &= x - 1; if (adj[v] & I) { ind = 0; break; } }
        if (ind && bip(m & ~I)) return 1;
        if (!I) break;
    }
    return 0;
}
int main(void) {
    char line[256]; long tot = 0, non = 0, crit = 0;
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\r\n")] = 0; if (!line[0]) continue;
        parse(line); tot++; set all = (1u << n) - 1;
        if (c3(all)) continue;
        non++; int cr = 1;
        for (int v = 0; v < n && cr; v++) if (!c3(all & ~(1u << v))) cr = 0;
        crit += cr;
    }
    printf("graphs %ld non3col %ld critical %ld\n", tot, non, crit);
    return 0;
}
