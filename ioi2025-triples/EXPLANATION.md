# IOI 2025: Triple Peaks

## Key observation

For i < j < k, let a = j−i, b = k−j and c = a+b = k−i. One peak must have height c, the largest of the three. Split into cases by which peak has it.

## Part I

Checking every triple is O(N³). Instead, fix one thing and calculate the others.

- **Case A, left peak has c:** `k = i + H[i]`. Then `j = k − H[k]` (if H[k] = b) or `j = i + H[k]` (if H[k] = a). O(N).
- **Case B, right peak has c:** the mirror image, `i = k − H[k]`. O(N).
- **Case C1, middle has c, H[i] = a and H[k] = b:** `j = i + H[i]`, `k = i + H[j]`, then check H[k]. O(N).
- **Case C2, middle has c, H[i] = b and H[k] = a:** let x = H[i] and y = H[k]. Then `i + x = k − y`. Call that meeting point s:
  - i = s − x
  - k = s + y
  - j = s + y − x, and H[j] must be x + y

For each s, list the possible i's (L) and k's (R).

- If `|L|·|R| ≤ N`, try every pair.
- Otherwise try every j: since `H[j] = x+y` and `j − s = y−x`, solve for x and y and check them.

**Speed:** each s costs `min(|L|·|R|, N) ≤ √N · √(|L|·|R|) ≤ √N · (|L|+|R|)/2`. Each peak is in at most one L and one R, so the total is O(N√N).

When x = y, C1 and C2 find the same triple, so C2 skips it.

## Part II

Pick numbers u < s < v. For each pair, put a peak at position = their sum, with height = their difference.

| Peak | Position | Height |
|---|---|---|
| i | u+s | s−u |
| j | u+v | v−u |
| k | s+v | v−s |

Then j−i = v−s, k−j = s−u and k−i = v−u, which are exactly the three heights. So it is always mythical.

As a graph: numbers are vertices, a placed pair is an edge, and every triangle is a mythical triple. Each position holds one peak, so each sum is used by only one edge.

1. Choose random numbers as vertices (fewer for small cases).
2. For each position t, choose the pair with sum t whose ends share the most neighbors.
3. Repeat for several passes. Unused positions get height 1.

M=20 is too small for this, so `small.cpp` uses hill climbing: change a height or two and keep the change if the count doesn't drop.

## Lessons for NOI

1. Take the easy subtasks first.
2. "Which one is the largest?" is a good way to split cases.
3. "Small groups one way, big groups another" is square root decomposition.
4. Write a brute force and compare on random tests.

## Files

- `triples.cpp`: Part I solution
- `test.cpp`: brute-force comparison
- `build.cpp`, `small.cpp`: construction searches
- `check.cpp`: checks the six output files
- `out_*.txt`: Part II answers
