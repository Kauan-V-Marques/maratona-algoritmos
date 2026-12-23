# Team Picker

**Topic:** Math / Combinatorics  
**Library:** `include/algo/math/combinatorics.hpp`

## Statement

A club with `n` members wants to know in how many ways it can choose `k` of them for a
team. Answer `Q` such questions modulo `1 000 000 007`.

## Input

First line `Q`. Next `Q` lines: `n k`.

## Output

One line per question: C(n, k) mod 1 000 000 007 (0 if k > n).

## Constraints

1 <= Q <= 10^5, 0 <= k, n <= 10^6

## Samples

Sample 1 - input (`samples/1.in`):

```
4
5 2
10 0
3 5
1000000 500000
```

Output (`samples/1.out`):

```
10
1
0
996692777
```

## Solution idea and complexity

O(maxN) to precompute factorials and inverse factorials, O(1) per question.
