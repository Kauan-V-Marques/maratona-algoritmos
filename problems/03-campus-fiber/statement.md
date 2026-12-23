# Campus Fiber

**Topic:** Graphs / Minimum spanning tree  
**Library:** `include/algo/graph/mst.hpp`

## Statement

The university wants to link its `N` buildings with fiber optic cable. `M` possible
cable routes are known, each connecting two buildings at a given cost. Choose routes so
that every building can reach every other one (possibly through other buildings) with
the minimum total cost.

## Input

First line `N M`. Next `M` lines: `a b c`, a bidirectional route between `a` and `b` costing `c`.

## Output

The minimum total cost, or `IMPOSSIBLE` if the buildings cannot all be connected.

## Constraints

1 <= N <= 10^5, 0 <= M <= 2*10^5, 1 <= c <= 10^9

## Samples

Sample 1 - input (`samples/1.in`):

```
4 5
1 2 3
2 3 1
3 4 4
1 4 2
1 3 5
```

Output (`samples/1.out`):

```
6
```

Sample 2 - input (`samples/2.in`):

```
3 1
1 2 7
```

Output (`samples/2.out`):

```
IMPOSSIBLE
```

## Solution idea and complexity

O(M log M) for sorting the edges plus near-constant DSU operations (Kruskal).
