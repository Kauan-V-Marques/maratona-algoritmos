# Energy Meter

**Topic:** Data structures / Fenwick tree  
**Library:** `include/algo/ds/fenwick.hpp`

## Statement

A building has `N` floors and an energy meter per floor, all starting at zero.
Events: `1 i x` - floor `i` consumes `x` more kWh; `2 l r` - report the total consumption
of floors `l..r` (inclusive).

## Input

First line `N Q`. Next `Q` lines: events.

## Output

One line per event of type 2.

## Constraints

1 <= N, Q <= 2*10^5, 0 <= x <= 10^9

## Samples

Sample 1 - input (`samples/1.in`):

```
4 6
1 1 5
1 3 2
2 1 3
1 2 4
2 2 4
2 4 4
```

Output (`samples/1.out`):

```
7
6
0
```

## Solution idea and complexity

O(log N) per event with a Fenwick tree (prefix sums + point updates).
