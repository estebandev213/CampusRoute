#include "algorithms/BFS.h"

#include <cstddef>
#include <queue>
#include <vector>

#include "algorithms/PathUtils.h"

namespace campusroute {

RouteResult bfs(const Graph& graph, VertexId origin, VertexId destination)
{
    detail::validateEndpoints(graph, origin, destination);

    RouteResult result;
    const detail::Stopwatch stopwatch;

    const std::size_t n = graph.size();
    std::vector<bool> discovered(n, false);
    std::vector<VertexId> predecessor(n, detail::kNoVertex);
    std::vector<int> parentWeight(n, 0);
    std::queue<VertexId> frontier;

    // Mark on discovery so a vertex is never enqueued twice.
    discovered[static_cast<std::size_t>(origin)] = true;
    frontier.push(origin);

    // The whole reachable component is processed, even after the destination
    // has been found (see docs/architecture.md).
    while (!frontier.empty()) {
        const VertexId current = frontier.front();
        frontier.pop();
        result.visitOrder.push_back(current); // BFS: order of queue extraction

        for (const Edge& edge : graph.neighbors(current)) { // ascending ID
            ++result.examinedEdges;
            const std::size_t next = static_cast<std::size_t>(edge.to);
            if (discovered[next]) {
                continue;
            }
            discovered[next] = true;
            predecessor[next] = current;
            parentWeight[next] = edge.weight;
            frontier.push(edge.to);
        }
    }

    detail::buildRoute(predecessor, parentWeight, discovered, origin, destination, result);
    result.visitedVertices = static_cast<int>(result.visitOrder.size());
    result.executionTimeUs = stopwatch.elapsedUs();
    return result;
}

} // namespace campusroute
