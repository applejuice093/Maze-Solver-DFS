// main.cpp - Command line entry point.
//
// Usage: maze_solver [--shortest] <file.edges>   ("-" reads stdin)
// Exit codes: 0 = path found, 1 = goal unreachable, 2 = usage or input error.
// Prints the path from start to goal, or exits with status 1 if none exists.
#include <iostream>
#include <string>

#include "bfs.h"
#include "dfs.h"
#include "graph.h"

static void usage(std::ostream& out, const char* prog) {
    out << "usage: " << prog << " [--shortest] <maze.edges | ->\n"
        << "Find a path from '# start' to '# goal' with depth first search.\n"
        << "  --shortest  use breadth first search to find a shortest path\n"
        << "Pass '-' to read the maze from standard input.\n"
        << "Exit status: 0 path found, 1 no path, 2 usage or input error.\n";
}

int main(int argc, char** argv) {
    bool shortest = false;
    std::string file;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            usage(std::cout, argv[0]);
            return 0;
        }
        if (arg == "--shortest") {
            shortest = true;
        } else if (arg.size() > 1 && arg[0] == '-') {
            std::cerr << "error: unknown option '" << arg << "'\n";
            usage(std::cerr, argv[0]);
            return 2;
        } else if (!file.empty()) {
            usage(std::cerr, argv[0]);  // more than one maze file
            return 2;
        } else {
            file = arg;
        }
    }
    if (file.empty()) {
        usage(std::cerr, argv[0]);
        return 2;
    }
    try {
        Maze maze = (file == "-") ? parseEdges(std::cin) : loadEdgesFile(file);
        std::vector<int> path = shortest ? solveBFS(maze) : solveDFS(maze);
        if (path.empty()) {
            std::cout << "No path from " << maze.start << " to " << maze.goal << "\n";
            return 1;
        }
        std::cout << "Path (" << path.size() << " cells): ";
        for (size_t i = 0; i < path.size(); ++i) {
            std::cout << (i ? " -> " : "") << path[i];
        }
        std::cout << "\n";
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << "\n";
        return 2;
    }
    return 0;
}
