# Warehouse Robot

**Topic:** Graphs / BFS  
**Library:** `include/algo/graph/bfs.hpp`

## Statement

An autonomous cart moves inside a rectangular warehouse divided into square cells.
Some cells hold shelves (`#`) and cannot be entered; free cells are `.`.
The cart starts at the cell marked `S` and must reach the charging dock `D`.
In one move it goes to an orthogonally adjacent free cell.
Find the minimum number of moves, or report that the dock is unreachable.

## Input

The first line has `R C`. The next `R` lines have `C` characters each from `{., #, S, D}`. Exactly one `S` and one `D` appear.

## Output

The minimum number of moves, or `-1` if the dock cannot be reached.

## Constraints

1 <= R, C <= 1000

## Samples

Sample 1 - input (`samples/1.in`):

```
4 5
S..#.
.#.#.
.#...
...#D
```

Output (`samples/1.out`):

```
7
```

Sample 2 - input (`samples/2.in`):

```
3 3
S#.
##.
..D
```

Output (`samples/2.out`):

```
-1
```

## Solution idea and complexity

O(R*C) time and memory: each cell enters the BFS queue at most once.
