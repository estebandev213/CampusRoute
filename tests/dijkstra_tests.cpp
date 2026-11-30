#include "algorithms/Dijkstra.h"
#include "core/Graph.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

using namespace campusroute;

namespace {
int failures = 0;
void expect(bool ok, const char* message)
{
    if (!ok) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
void route(const RouteResult& r, const std::vector<VertexId>& path, int meters)
{
    expect(r.reachable && r.path == path && r.totalDistance == meters
           && r.connections == static_cast<int>(path.size()) - 1, "route and cost");
}
template<class E, class F> void throws(F f)
{
    try { f(); expect(false, "exception required"); }
    catch (const E&) {}
    catch (...) { expect(false, "wrong exception"); }
}
void allPairs(const Graph& g)
{
    // Independent shortest-distance oracle (Floyd-Warshall).
    const auto n = g.size();
    constexpr long long inf = std::numeric_limits<long long>::max() / 4;
    std::vector<std::vector<long long>> d(n, std::vector<long long>(n, inf));
    for (std::size_t i = 0; i < n; ++i) {
        d[i][i] = 0;
        for (const auto& e : g.neighbors(static_cast<int>(i))) d[i][e.to] = e.weight;
    }
    for (std::size_t k = 0; k < n; ++k)
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j < n; ++j)
                d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            const auto r = dijkstra(g, static_cast<int>(i), static_cast<int>(j));
            expect(r.reachable == (d[i][j] != inf), "reachability vs oracle");
            std::vector<bool> seen(n, false);
            long long previous = -1;
            int examined = 0;
            for (auto v : r.visitOrder) {
                if (!g.contains(v)) { expect(false, "valid visit"); continue; }
                expect(!seen[v] && d[i][v] >= previous && d[i][v] != inf, "settled order");
                seen[v] = true; previous = d[i][v];
                examined += static_cast<int>(g.neighbors(v).size());
            }
            for (std::size_t v = 0; v < n; ++v)
                expect(seen[v] == (d[i][v] != inf), "full reachable component");
            expect(r.examinedEdges == examined &&
                   r.visitedVertices == static_cast<int>(r.visitOrder.size()), "metrics");
            if (!r.reachable) { expect(r.path.empty(), "empty unreachable path"); continue; }
            expect(r.totalDistance == d[i][j], "distance vs oracle");
            if (r.path.empty()) { expect(false, "nonempty route"); continue; }
            expect(r.path.front() == static_cast<int>(i) && r.path.back() == static_cast<int>(j),
                   "path endpoints");
            long long sum = 0;
            for (std::size_t k = 1; k < r.path.size(); ++k) {
                if (!g.contains(r.path[k-1])) { expect(false, "valid path vertex"); break; }
                const auto& neighbors = g.neighbors(r.path[k-1]);
                const auto edge = std::find_if(neighbors.begin(), neighbors.end(),
                    [&](const Edge& e) { return e.to == r.path[k]; });
                if (edge == neighbors.end()) { expect(false, "path edge exists"); break; }
                sum += edge->weight;
            }
            expect(sum == r.totalDistance && r.connections == static_cast<int>(r.path.size()) - 1,
                   "path weight and edge count");
        }
    }
}
}

int main()
{
    const auto campus = makeCampusGraph();
    route(dijkstra(campus, 0, 3), {0,2,3}, 100);
    route(dijkstra(campus, 0, 4), {0,2,3,4}, 150);
    route(dijkstra(campus, 0, 0), {0}, 0);
    route(dijkstra(campus, 11, 11), {11}, 0);
    expect(!dijkstra(campus, 0, 11).reachable, "isolated destination");
    expect(!dijkstra(campus, 11, 0).reachable, "isolated origin");
    throws<std::out_of_range>([&] { dijkstra(campus, -1, 0); });
    throws<std::out_of_range>([&] { dijkstra(campus, 0, 12); });
    allPairs(campus);

    Graph tie({"A","B","C","D"});
    tie.addUndirectedEdge(0,1,1); tie.addUndirectedEdge(0,2,1);
    tie.addUndirectedEdge(1,3,1); tie.addUndirectedEdge(2,3,1);
    route(dijkstra(tie,0,3), {0,1,3}, 2);
    expect(dijkstra(tie,0,3).visitOrder == std::vector<VertexId>{0,1,2,3}, "tie order");

    Graph stale({"A","B","C"});
    stale.addUndirectedEdge(0,1,20); stale.addUndirectedEdge(0,2,1);
    stale.addUndirectedEdge(2,1,0);
    const auto r = dijkstra(stale,0,1);
    route(r, {0,2,1}, 1);
    expect(r.visitOrder == std::vector<VertexId>{0,2,1} && r.examinedEdges == 6,
           "stale queue entry is not processed twice");
    allPairs(stale);

    Graph large({"A","B","C"});
    large.addUndirectedEdge(0,1,std::numeric_limits<int>::max());
    large.addUndirectedEdge(1,2,1);
    route(dijkstra(large,0,1), {0,1}, std::numeric_limits<int>::max());
    throws<std::overflow_error>([&] { dijkstra(large,0,2); });
    if (failures) return 1;
    std::cout << "Dijkstra checks passed (all 144 campus pairs, ties, stale entries, zero weights and invalid inputs).\n";
}
