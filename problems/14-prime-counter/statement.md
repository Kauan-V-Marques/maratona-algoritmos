# Prime Counter

**Topic:** Math / Sieve  
**Library:** `include/algo/math/sieve.hpp`

## Statement

Answer `Q` questions: for each pair `l r`, how many prime numbers lie in `[l, r]`?

## Input

First line `Q`. Next `Q` lines: `l r`.

## Output

One line per question.

## Constraints

1 <= Q <= 10^5, 1 <= l <= r <= 10^7

## Samples

Sample 1 - input (`samples/1.in`):

```
4
1 10
10 20
1 1
97 100
```

Output (`samples/1.out`):

```
4
4
0
1
```

## Solution idea and complexity

O(maxR) linear sieve plus prefix sums, then O(1) per question.
