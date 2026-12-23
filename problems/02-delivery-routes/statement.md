# Delivery Routes

**Topic:** Graphs / Dijkstra  
**Library:** `include/algo/graph/dijkstra.hpp`

## Statement

A courier company has `N` pickup points connected by `M` one-way roads, each with a
travel time in minutes. All trips leave from point 1. For every point, compute the
fastest travel time from point 1.

## Input

First line `N M`. Each of the next `M` lines has `a b t`: a one-way road from `a` to `b` taking `t` minutes.

## Output

`N` integers separated by spaces: the fastest time to points `1..N`, or `-1` for unreachable points.

## Constraints

1 <= N <= 2*10^5, 0 <= M <= 4*10^5, 0 <= t <= 10^9

## Samples

Sample 1 - input (`samples/1.in`):

```
5 6
1 2 4
1 3 1
3 2 2
2 4 5
3 4 8
4 1 1
```

Output (`samples/1.out`):

```
0 3 1 8 -1
```

## Solution idea and complexity

O((N + M) log N) with a binary heap and lazy deletion of stale entries.
