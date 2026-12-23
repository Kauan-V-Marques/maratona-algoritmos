# Robot Parts

**Topic:** Dynamic programming / 0-1 knapsack  
**Library:** `include/algo/dp/knapsack.hpp`

## Statement

A robotics team can carry at most `W` grams of spare parts to a competition. There are
`N` parts; part `i` weighs `w_i` grams and has a usefulness score `v_i`. Each part can be
taken at most once. Maximize the total usefulness.

## Input

First line `N W`. Next `N` lines: `w_i v_i`.

## Output

The maximum total usefulness.

## Constraints

1 <= N <= 100, 1 <= W <= 10^5, 1 <= w_i <= W, 0 <= v_i <= 10^9

## Samples

Sample 1 - input (`samples/1.in`):

```
4 10
5 10
4 40
6 30
3 50
```

Output (`samples/1.out`):

```
90
```

## Solution idea and complexity

O(N*W) time, O(W) memory (single array iterated from high to low capacity).
