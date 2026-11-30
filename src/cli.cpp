#include "algorithms/BFS.h"
#include "algorithms/DFS.h"
#include "algorithms/Dijkstra.h"
#include "core/Graph.h"

#include <iostream>
#include <stdexcept>
#include <string>

using namespace campusroute;

int main(int argc, char** argv)
{
    if (argc != 4) {
        std::cerr << "Usage: campusroute_cli bfs|dfs|dijkstra A L\n";
        return 2;
    }
    try {
        const Graph graph = makeCampusGraph();
        const auto vertex = [&](const std::string& s) -> VertexId {
            if (s.size() != 1 || s[0] < 'A' || s[0] > 'L')
                throw std::invalid_argument("vertex must be A-L");
            return s[0] - 'A';
        };
        const auto o = vertex(argv[2]), d = vertex(argv[3]);
        const std::string algorithm = argv[1];
        RouteResult r;
        if (algorithm == "bfs") r = bfs(graph,o,d);
        else if (algorithm == "dfs") r = dfs(graph,o,d);
        else if (algorithm == "dijkstra") r = dijkstra(graph,o,d);
        else throw std::invalid_argument("unknown algorithm");
        std::cout << "CampusRoute | " << algorithm << " | " << argv[2] << " -> " << argv[3] << '\n';
        if (r.reachable) {
            std::cout << "Path: ";
            for (std::size_t i = 0; i < r.path.size(); ++i)
                std::cout << (i ? " -> " : "") << char('A' + r.path[i]);
            std::cout << "\nDistance: " << r.totalDistance << " m\nConnections: " << r.connections << '\n';
        } else std::cout << "No route\n";
        std::cout << "Visit order:";
        for (auto v : r.visitOrder) std::cout << ' ' << char('A' + v);
        std::cout << "\nVisited: " << r.visitedVertices << "\nAdjacency entries examined: "
                  << r.examinedEdges << "\nExecution: " << r.executionTimeUs << " us\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 2;
    }
}
