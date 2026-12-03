// bfs.h - Breadth First Search shortest path over a Maze.
//
// DFS finds *a* path; BFS finds a path with the fewest cells, which is useful
// for comparing how far the DFS route wanders from the optimum.
#ifndef MAZE_BFS_H
#define MAZE_BFS_H

#include <vector>

#include "graph.h"

// Returns a shortest sequence of nodes from maze.start to maze.goal, or an
// empty vector if the goal is unreachable. Neighbours are visited in
// ascending order, so among equally short paths the result is deterministic.
std::vector<int> solveBFS(const Maze& maze);

#endif
