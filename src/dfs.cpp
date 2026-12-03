// dfs.cpp - Iterative DFS with backtracking.
//
// An explicit stack is used instead of recursion so very large mazes cannot
// overflow the call stack.
#include "dfs.h"

#include <algorithm>
#include <map>
#include <set>
#include <utility>

std::vector<int> solveDFS(const Maze& maze) {
    // A start cell that is not part of the maze can never lead anywhere,
    // even when it equals the goal.
    if (!maze.hasNode(maze.start)) return {};
    if (maze.start == maze.goal) return {maze.start};

    // Sort every neighbour list once up front. Previously the list of the
    // current node was copied and re-sorted on every loop iteration, which
    // made the search O(E * deg log deg) instead of O(V + E).
    std::map<int, std::vector<int>> sorted = maze.adj;
    // Repeated edges ("1 2" and "2 1") and self-loops ("3 3") are legal in
    // .edges files; drop them here so every neighbour is tried only once.
    for (auto& [node, nbrs] : sorted) {
        std::sort(nbrs.begin(), nbrs.end());
        nbrs.erase(std::unique(nbrs.begin(), nbrs.end()), nbrs.end());
        nbrs.erase(std::remove(nbrs.begin(), nbrs.end(), node), nbrs.end());
    }

    std::set<int> visited{maze.start};
    // Each frame: (node, index of next neighbour to try).
    std::vector<std::pair<int, size_t>> stack{{maze.start, 0}};

    while (!stack.empty()) {
        auto& [node, next] = stack.back();
        const std::vector<int>& nbrs = sorted.at(node);

        if (next >= nbrs.size()) {  // dead end: backtrack
            stack.pop_back();
            continue;
        }
        int nb = nbrs[next++];
        if (visited.count(nb)) continue;
        visited.insert(nb);
        stack.push_back({nb, 0});  // invalidates node/next; not used again
        if (nb == maze.goal) break;
    }

    std::vector<int> path;
    if (!stack.empty() && stack.back().first == maze.goal) {
        for (const auto& frame : stack) path.push_back(frame.first);
    }
    return path;
}
