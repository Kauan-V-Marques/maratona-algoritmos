# One-Way City

**Topic:** Graphs / Strongly connected components  
**Library:** `include/algo/graph/scc.hpp`

## Statement

A city has `N` intersections and `M` one-way streets. A *district* is a maximal set of
intersections where every intersection can reach every other one of the set using
streets in their allowed direction. Count the districts and the size of the largest one.

## Input

First line `N M`. Next `M` lines: `a b`, a street from `a` to `b`.

## Output

Two integers: the number of districts and the size of the largest district.

## Constraints

1 <= N <= 2*10^5, 0 <= M <= 4*10^5

## Samples

Sample 1 - input (`samples/1.in`):

```
7 8
1 2
2 3
3 1
3 4
4 5
5 4
6 7
5 6
```

Output (`samples/1.out`):

```
4 3
```

## Solution idea and complexity

O(N + M) with an iterative Tarjan (no recursion, safe for deep graphs).
