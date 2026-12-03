// bfs.cpp - Breadth First Search shortest path.
#include "bfs.h"

#include <algorithm>
#include <map>
#include <queue>

std::vector<int> solveBFS(const Maze& maze) {
    if (!maze.hasNode(maze.start)) return {};
    if (maze.start == maze.goal) return {maze.start};

    // parent[n] = node we came from; also serves as the visited set.
    std::map<int, int> parent{{maze.start, maze.start}};
    std::queue<int> frontier;
    frontier.push(maze.start);

    while (!frontier.empty()) {
        int node = frontier.front();
        frontier.pop();
        std::vector<int> nbrs = maze.adj.at(node);
        std::sort(nbrs.begin(), nbrs.end());
        for (int nb : nbrs) {
            if (parent.count(nb)) continue;
            parent[nb] = node;
            if (nb == maze.goal) {
                std::vector<int> path{nb};
                while (path.back() != maze.start) {
                    path.push_back(parent.at(path.back()));
                }
                std::reverse(path.begin(), path.end());
                return path;
            }
            frontier.push(nb);
        }
    }
    return {};
}
