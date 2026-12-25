# Erdős Problem #738 — triangle-free graphs without an induced tree: exact census up to 15 vertices, and up to 17 for the hardest trees

Problem #738 (Gyárfás) asks whether every triangle-free graph of infinite chromatic number contains every finite tree as an induced subgraph. By the de Bruijn–Erdős compactness theorem this is the triangle-free case of the Gyárfás–Sumner conjecture.

**Status note (24 Dec 2026).** A Lean proof of the finite Gyárfás–Sumner conjecture by J. Hodor, F. Illingworth, P. Micek and R. Steiner (Palomar Registry PALOMAR-2026-12-16-000053, repository RaphaelSteiner21/gyarfas-sumner) together with the compactness bridge of dumbjack/erdos-738-lean is proposed as a solution of #738 in google-deepmind/formal-conjectures PR #11047 (open, not merged as of 24 Dec). This repository does **not** solve the problem and does not depend on that proof. It is a finite, exact computation that extends the bounded-host census published by erdosproblemaday.com (working report on #738, July 2026: all hosts with at most 13 vertices). An existence proof of a bound gives no exact small values, so the table below is not implied by it.

## Quantity

For a finite tree T let

M_n(T) = max { χ(G) : G triangle-free, no induced copy of T, |V(G)| ≤ n }.

Every non-3-colourable graph has a 4-vertex-critical induced subgraph, which is connected with minimum degree ≥ 3, and induced-T-freeness passes to induced subgraphs. The smallest triangle-free 5-chromatic graph has 22 vertices (Jensen–Royle). So for n ≤ 21 and every tree with at least 5 vertices (C5 gives ≥ 3), M_n(T) ∈ {3, 4}, and M_n(T) = 4 exactly when some connected, triangle-free, minimum-degree-≥3, non-3-colourable graph on at most n vertices has no induced T.

## Results (computer-assisted)

1. **Full census to 15 vertices.** All connected triangle-free graphs with minimum degree ≥ 3 on 11–15 vertices (nauty `geng -t -d3 -c`, 1,303,389,668 graphs in total; 1,273,353,395 at n = 15) were tested for 3-colourability and 4-vertex-criticality:

   | n | graphs | not 3-colourable | 4-vertex-critical |
   |---|---|---|---|
   | 11 | 2,052 | 1 | 1 (Grötzsch) |
   | 12 | 36,223 | 14 | 4 |
   | 13 | 874,997 | 487 | 31 |
   | 14 | 29,123,001 | 30,390 | 1,080 |
   | 15 | 1,273,353,395 | 2,539,411 | 49,015 |

2. **Exact M_n(T) for every tree with 6 to 9 vertices (6 + 11 + 23 + 47 = 87 trees) and every n ≤ 15:**
   * M_n(T) = 4 from n = 11 on (Grötzsch graph `J?BD@g]Qvo?` as witness) for 82 of the 87 trees;
   * M_n(K_{1,5}) = 3 for n ≤ 11 and 4 from n = 12 (witness `K?BD@hWFf_HW`);
   * M_n(T) = 3 for all n ≤ 15 for the four trees S(1,1,1,2), S(2,2) (double star), S(1,2,2) and S(1,1,2,2) (spiders written by arm lengths).
   This reproduces the published n = 13 table and extends it to n = 15 and to 8- and 9-vertex trees.

3. **The four exceptional trees, up to 17 vertices.** Every triangle-free graph on at most 17 vertices with no induced S(1,1,2,2) is 3-colourable, and the same holds for the double star S(2,2). Since S(1,1,2,2) contains S(1,1,1,2) and S(1,2,2) as induced subtrees, M_n(T) = 3 for all four trees and every n ≤ 17. (Method: geng with a PRUNE hook that rejects a partial graph as soon as its newest vertex lies in an induced copy of T; induced-T-freeness is hereditary and geng builds every graph through its induced subgraphs on vertices 0..k−1, so nothing is lost. Counts of generated graphs: S(1,1,2,2)-free: 967,060 at n = 15, 3,782,456 at n = 16, 14,302,953 at n = 17; S(2,2)-free: 112,095 / 448,385 / 1,847,694; in every case 0 non-3-colourable.)

So for these four radius-2 trees no 4-chromatic triangle-free example exists below 18 vertices.

## Checks

* Our pipeline reproduces every number of the erdosproblemaday.com table at n = 13, including both 4-chromatic witnesses.
* **Blind referee** (a separate Claude instance that did not see our outputs): wrote its own 3-colouring test (backtracking), a second, different one (G is 3-colourable iff some independent set leaves a bipartite graph), its own induced-tree search, a brute-force subset classifier and a pure-Python reference (3^n colourings, all k-subsets). It reproduced, from raw geng output, the counts for n = 11–14 above, the minimum order for every tree on 6–8 vertices, and the pruned counts for S(1,1,2,2)-free and S(2,2)-free graphs at n = 13, 14 (49,801 / 233,499 and 6,861 / 28,691, all 3-colourable); these pruned counts equal the counts obtained by filtering the full geng output. It then reviewed `src/` and found no logic error (pruning on the last vertex is sufficient; the embedding search tries every tree vertex as the image of the new vertex; the colouring symmetry-breaking only forbids skipping a colour).
* Not checked: geng itself is trusted (completeness, no duplicates); n = 15 counts and the n = 16, 17 pruned runs were done by one implementation only; no literature comparison of the 4-critical counts.

## Files

* `src/proc.c` – geng OUTPROC: keeps 4-vertex-critical graphs. `src/prune.c` – geng PRUNE (induced T through the newest vertex) + OUTPROC reporting non-3-colourable graphs. `src/trees.c` – induced trees of 6–9 vertices in each critical graph, minimum order per tree.
* `data/crit_11..14.g6`, `data/crit_15.g6.gz` – all 4-vertex-critical triangle-free graphs of order 11–15 (graph6). `data/trees_min_order_le15.txt` – per-tree minimum order and witness. `data/log_*` – run logs.
* `review/` – the referee's independent programs (`filt.c`, `cert.c`, `brute.c`, `ref.py`, `gen_trees.py`, `trees.txt`).

## Reproduce

```
NA=path/to/nauty2_8_8   # nauty 2.8.8
gcc -O3 -o geng738 -DMAXN=WORDSIZE -DWORDSIZE=32 -DOUTPROC=proc738 -DSUMMARY=summ738 -I$NA $NA/geng.c src/proc.c $NA/{gtools,nautil,nauty,naugraph,schreier,naurng,gtnauty,nausparse,naututil,nautinv}.c
for n in 11 12 13 14; do ./geng738 -t -d3 -c -q $n > crit_$n.g6; done
for r in 0 1 2 3; do ./geng738 -t -d3 -c -q 15 $r/4 > crit_15_$r.g6 & done   # ~15 min on 4 cores
gcc -O3 -o gengT -DMAXN=WORDSIZE -DWORDSIZE=32 -DPRUNE=prune738 -DOUTPROC=out738 -DSUMMARY=summ738 -I$NA $NA/geng.c src/prune.c $NA/{gtools,...}.c
TREE738=0 ./gengT -t -d3 -c -q 17 0/3   # S(1,1,2,2); TREE738=1: S(2,2)
gcc -O2 -o trees src/trees.c; cat crit_1*.g6 | ./trees 6 9
```

Computations were done with Claude (Anthropic) under the supervision of the repository owner; no human has checked the runs.

## Second session (independent recheck, 25 Dec 2026)

A separate session, on another machine, decoded every graph in `data/crit_11..14.g6` (1 + 4 + 31 + 1,080, no duplicates) and checked with its own Python code that each one is connected, triangle-free, has minimum degree ≥ 3, is not 3-colourable and becomes 3-colourable after deleting any vertex. It also checked that `data/crit_15.g6.gz` holds 49,015 distinct graphs and that a random sample of 300 of them passes the same test. It did not rerun geng, the n = 15 census or the pruned n = 16, 17 runs.
