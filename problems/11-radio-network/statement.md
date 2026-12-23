# Radio Network

**Topic:** Data structures / DSU  
**Library:** `include/algo/ds/dsu.hpp`

## Statement

`N` field robots start isolated. Operators either link two robots by radio (`L a b`) or
ask whether two robots can exchange messages through any chain of links (`Q a b`). After
each query also print how many separate groups currently exist.

## Input

First line `N Q`. Next `Q` lines: `L a b` or `Q a b`.

## Output

For every `Q`: `YES g` or `NO g`, where `g` is the current number of groups.

## Constraints

1 <= N, Q <= 2*10^5

## Samples

Sample 1 - input (`samples/1.in`):

```
5 6
L 1 2
Q 1 3
L 2 3
Q 1 3
L 4 5
Q 3 5
```

Output (`samples/1.out`):

```
NO 4
YES 3
NO 2
```

## Solution idea and complexity

O(alpha(N)) amortized per operation with path halving and union by size.
