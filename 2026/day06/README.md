# Advent of Code 2026 - Day 6

Puzzle: https://adventofcode.com/2026/day/6

Today was brutal, one of the hardest ones I've met. The idea for this problem sounds extremely simple on paper, but implementing it is another story to tell.

## Part 1

- Find a node with degree 2, that will be a corner of the grid
- From that node, walk alongside the edge of the grid by only stepping through nodes of degree 3 or fewer, stop when we encounter another corner. Nodes recorded during the walk will be a side of the grid.
- Repeat the step above 2 more times to grab the opposite side of our first one.
- Pick the midpoint of side 1 and side 3 (opposite of side 1), and perform a bfs simultaneously from both nodes
- The first node that gets visited by both midpoints' bfs is the center of the grid, thus our answer.

## Part 2

- Use the same method from part 1 to find a side of our grid, this time we only need one.
- Perform a multi-source bfs with all nodes from the aforementioned side, label each one with a coordinate accordingly. Note that we don't need to label their coordinates correctly in this first pass, we only need the relative order between the nodes.
- Check all pairs (1, 2), (1, 3), (2, 3). Suppose we're comparing (i, j), let dx_g = x_g[j] - x_g[i], dy_g = y_g[j] - y_g[i] where x_g and y_g are the coordinates given by the problem. Similarly, let dx_l = x_l[j] - x_l[i], dy_l = y_l[j] - y_l[i] where x_l and y_l are coordinates labeled with our bfs above.
- Compare between (dx_g, dx_l) and (dy_g, dy_l), there are three possible cases: swap x_l and y_l (if |x_l| != |x_g| and |y_l| != |y_g|), reverse x_l (x_l := max(x_l) - x_l), reverse y_l (y_l := max(y_l) - y_l)
- Finally, fetch x_l[2026] and y_l[2026]. Since x_l and y_l have their origin set at (0, 0), we need to shift them to match x_g and y_g

## Notes

I like this problem at lot. Thanks AoC 2026! Looking forward to more mayhem and chaos in the next 6 days!!