# Typo Fixer

**Topic:** Dynamic programming / Edit distance  
**Library:** `include/algo/dp/edit_distance.hpp`

## Statement

A spell checker suggests corrections by measuring how different two words are. One
operation inserts a character, deletes a character, or replaces a character with another.
Given two words, find the minimum number of operations to transform the first into the
second.

## Input

Two lines, each with a non-empty word of lowercase letters.

## Output

The minimum number of operations.

## Constraints

1 <= |a|, |b| <= 5000

## Samples

Sample 1 - input (`samples/1.in`):

```
kitten
sitting
```

Output (`samples/1.out`):

```
3
```

Sample 2 - input (`samples/2.in`):

```
robot
robot
```

Output (`samples/2.out`):

```
0
```

## Solution idea and complexity

O(|a|*|b|) time, O(min(|a|,|b|)) memory with two rolling rows.
