# Log Scanner

**Topic:** Strings / KMP  
**Library:** `include/algo/strings/kmp.hpp`

## Statement

A telemetry log is a long string of characters. Count how many times a given error code
appears in the log (occurrences may overlap) and print the 1-based position of the first
occurrence.

## Input

Line 1: the log `T`. Line 2: the pattern `P`. Both have no spaces.

## Output

Two integers: the number of occurrences and the first position (`-1` if none).

## Constraints

1 <= |P| <= |T| <= 10^6

## Samples

Sample 1 - input (`samples/1.in`):

```
abababcab
aba
```

Output (`samples/1.out`):

```
2 1
```

Sample 2 - input (`samples/2.in`):

```
sensors
xyz
```

Output (`samples/2.out`):

```
0 -1
```

## Solution idea and complexity

O(|T| + |P|) using the prefix function.
