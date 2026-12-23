# Battery Monitor

**Topic:** Data structures / Segment tree  
**Library:** `include/algo/ds/segment_tree.hpp`

## Statement

A rack holds `N` batteries with known charge levels. Two kinds of events happen:
`1 i x` - battery `i` is replaced and now has charge `x`;
`2 l r` - report the lowest charge among batteries `l..r` (inclusive).

## Input

First line `N Q`. Second line: `N` initial charges. Next `Q` lines: events.

## Output

One line per event of type 2 with the answer.

## Constraints

1 <= N, Q <= 2*10^5, 0 <= charges <= 10^9

## Samples

Sample 1 - input (`samples/1.in`):

```
5 5
8 3 6 2 9
2 1 3
2 3 5
1 4 10
2 3 5
2 1 5
```

Output (`samples/1.out`):

```
3
2
6
3
```

## Solution idea and complexity

O(N) build and O(log N) per event with an iterative segment tree.
