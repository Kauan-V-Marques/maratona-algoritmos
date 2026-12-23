# Rising Signal

**Topic:** Dynamic programming / LIS  
**Library:** `include/algo/dp/lis.hpp`

## Statement

A temperature sensor recorded `N` readings. Remove as few readings as possible so the
remaining sequence (in the original order) is strictly increasing. Print how many readings
remain.

## Input

First line `N`. Second line: `N` integers.

## Output

The length of the longest strictly increasing subsequence.

## Constraints

1 <= N <= 2*10^5, |a_i| <= 10^9

## Samples

Sample 1 - input (`samples/1.in`):

```
8
3 1 4 1 5 9 2 6
```

Output (`samples/1.out`):

```
4
```

Sample 2 - input (`samples/2.in`):

```
5
7 7 7 7 7
```

Output (`samples/2.out`):

```
1
```

## Solution idea and complexity

O(N log N) with patience sorting (binary search over the tails array).
