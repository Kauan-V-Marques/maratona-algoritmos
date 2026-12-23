# LED Pattern

**Topic:** Strings / Z-function  
**Library:** `include/algo/strings/z_function.hpp`

## Statement

A LED strip shows a sequence of colours encoded as letters. The sequence was produced by
repeating a shorter block some number of times. Find the length of the shortest block
whose repetition gives exactly the whole sequence.

## Input

One line with the sequence `S` (lowercase letters).

## Output

The length of the shortest repeating block (`|S|` if none shorter exists).

## Constraints

1 <= |S| <= 10^6

## Samples

Sample 1 - input (`samples/1.in`):

```
abcabcabc
```

Output (`samples/1.out`):

```
3
```

Sample 2 - input (`samples/2.in`):

```
abcab
```

Output (`samples/2.out`):

```
5
```

## Solution idea and complexity

O(|S|): compute the Z-function, then test each divisor p with z[p] == |S| - p.
