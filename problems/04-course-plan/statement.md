# Course Plan

**Topic:** Graphs / Topological sort  
**Library:** `include/algo/graph/toposort.hpp`

## Statement

A student must take `N` courses numbered `1..N`. Some courses have prerequisites:
course `a` must be taken before course `b`. Print an order to take all courses that
respects every prerequisite. Among all valid orders print the lexicographically smallest
one. If no valid order exists, report it.

## Input

First line `N M`. Next `M` lines: `a b` meaning `a` must come before `b`.

## Output

`N` course numbers separated by spaces, or `IMPOSSIBLE`.

## Constraints

1 <= N <= 10^5, 0 <= M <= 2*10^5

## Samples

Sample 1 - input (`samples/1.in`):

```
5 4
3 1
1 2
5 2
4 5
```

Output (`samples/1.out`):

```
3 1 4 5 2
```

Sample 2 - input (`samples/2.in`):

```
3 3
1 2
2 3
3 1
```

Output (`samples/2.out`):

```
IMPOSSIBLE
```

## Solution idea and complexity

O((N + M) log N): Kahn's algorithm with a min-heap instead of a FIFO queue.
