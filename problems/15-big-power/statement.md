# Big Power

**Topic:** Math / Modular exponentiation  
**Library:** `include/algo/math/modpow.hpp`

## Statement

For each test, compute `a^b mod m`.

## Input

First line `T`. Next `T` lines: `a b m`.

## Output

One line per test.

## Constraints

1 <= T <= 10^5, 0 <= a, b <= 10^18, 1 <= m <= 10^18

## Samples

Sample 1 - input (`samples/1.in`):

```
4
2 10 1000
3 0 7
123456789 987654321 1000000007
5 3 1
```

Output (`samples/1.out`):

```
24
1
652541198
0
```

## Solution idea and complexity

O(log b) per test; products use 128-bit integers to avoid overflow.
