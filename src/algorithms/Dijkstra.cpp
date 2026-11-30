#include "algorithms/Dijkstra.h"
#include "algorithms/PathUtils.h"

#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace campusroute {

RouteResult dijkstra(const Graph& graph, VertexId origin, VertexId destination)
{
    detail::validateEndpoints(graph, origin, destination);
    const detail::Stopwatch stopwatch;
    RouteResult result;
    const auto n = graph.size();
    using Distance = long long;
    constexpr Distance infinity = std::numeric_limits<Distance>::max();
    using Entry = std::pair<Distance, VertexId>;

    std::vector<Distance> distance(n, infinity);
    std::vector<VertexId> predecessor(n, detail::kNoVertex);
    std::vector<bool> settled(n, false);
    // Pair comparison breaks distance ties by vertex ID.
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> frontier;
    distance[origin] = 0;
    frontier.emplace(0, origin);

    // Complete traversal, even when destination has already been settled.
    while (!frontier.empty()) {
        const auto [cost, u] = frontier.top();
        frontier.pop();
        if (cost != distance[u] || settled[u]) continue;
        settled[u] = true;
        result.visitOrder.push_back(u);

        for (const auto& edge : graph.neighbors(u)) {
            ++result.examinedEdges;
            const auto v = edge.to;
            if (settled[v]) continue;
            if (cost > infinity - edge.weight)
                throw std::overflow_error("distance exceeds supported range");
            const Distance candidate = cost + edge.weight;
            if (candidate < distance[v]) {
                distance[v] = candidate;
                predecessor[v] = u;
                frontier.emplace(candidate, v);
            }
        }
    }

    if (settled[destination]) {
        if (distance[destination] > std::numeric_limits<int>::max())
            throw std::overflow_error("route exceeds RouteResult distance range");
        result.reachable = true;
        result.totalDistance = static_cast<int>(distance[destination]);
        for (VertexId v = destination; v != origin; v = predecessor[v])
            result.path.push_back(v);
        result.path.push_back(origin);
        std::reverse(result.path.begin(), result.path.end());
        result.connections = static_cast<int>(result.path.size()) - 1;
    }
    result.visitedVertices = static_cast<int>(result.visitOrder.size());
    result.executionTimeUs = stopwatch.elapsedUs();
    return result;
}

} // namespace campusroute
