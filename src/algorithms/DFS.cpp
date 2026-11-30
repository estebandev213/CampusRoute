#include "algorithms/DFS.h"

#include <cstddef>
#include <utility>
#include <vector>

#include "algorithms/PathUtils.h"

namespace campusroute {

RouteResult dfs(const Graph& graph, VertexId origin, VertexId destination)
{
    detail::validateEndpoints(graph, origin, destination);

    RouteResult result;
    const detail::Stopwatch stopwatch;

    const std::size_t n = graph.size();
    std::vector<bool> discovered(n, false);
    std::vector<VertexId> predecessor(n, detail::kNoVertex);
    std::vector<int> parentWeight(n, 0);

    // Iterative DFS: each frame is (vertex, index of the next neighbor to try).
    std::vector<std::pair<VertexId, std::size_t>> stack;

    discovered[static_cast<std::size_t>(origin)] = true;
    result.visitOrder.push_back(origin); // DFS: order of discovery
    stack.emplace_back(origin, 0);

    // Explores the whole reachable component, even after finding the destination.
    while (!stack.empty()) {
        auto& frame = stack.back();
        const std::vector<Edge>& neighbors = graph.neighbors(frame.first);

        if (frame.second >= neighbors.size()) {
            stack.pop_back(); // all neighbors tried: backtrack
            continue;
        }

        const Edge& edge = neighbors[frame.second++]; // ascending ID
        ++result.examinedEdges;
        const std::size_t next = static_cast<std::size_t>(edge.to);
        if (discovered[next]) {
            continue;
        }

        discovered[next] = true;
        predecessor[next] = frame.first;
        parentWeight[next] = edge.weight;
        result.visitOrder.push_back(edge.to);
        stack.emplace_back(edge.to, 0); // invalidates `frame`; not used afterwards
    }

    detail::buildRoute(predecessor, parentWeight, discovered, origin, destination, result);
    result.visitedVertices = static_cast<int>(result.visitOrder.size());
    result.executionTimeUs = stopwatch.elapsedUs();
    return result;
}

} // namespace campusroute
