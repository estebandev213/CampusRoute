#include "algorithms/BFS.h"
#include "algorithms/DFS.h"
#include "core/Graph.h"
#include "core/RouteResult.h"

#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using campusroute::Graph;
using campusroute::RouteResult;
using campusroute::VertexId;
using Path = std::vector<VertexId>;
using Algorithm = std::function<RouteResult(const Graph&, VertexId, VertexId)>;

int failures = 0;

void expect(bool condition, const std::string& message)
{
    if (!condition) {
        std::cerr << "FAIL: " << message << std::endl;
        ++failures;
    }
}

template <typename Exception, typename Operation>
void expectThrows(Operation operation, const std::string& message)
{
    try {
        operation();
        std::cerr << "FAIL: " << message << " (no exception)" << std::endl;
        ++failures;
    } catch (const Exception&) {
    } catch (...) {
        std::cerr << "FAIL: " << message << " (unexpected exception)" << std::endl;
        ++failures;
    }
}

// A=0 B=1 C=2 D=3 E=4 F=5 G=6 H=7 I=8 J=9 K=10 L=11
void checkRoute(const std::string& label, const RouteResult& r,
                const Path& path, int distance)
{
    expect(r.reachable, label + ": reachable");
    expect(r.path == path, label + ": path");
    expect(r.totalDistance == distance, label + ": totalDistance");
    expect(r.connections == static_cast<int>(path.size()) - 1, label + ": connections");
}

void checkUnreachable(const std::string& label, const RouteResult& r)
{
    expect(!r.reachable, label + ": not reachable");
    expect(r.path.empty(), label + ": empty path");
    expect(r.totalDistance == 0 && r.connections == 0, label + ": zero distance/connections");
}

void checkCommon(const std::string& name, const Algorithm& run, const Graph& g,
                 const Path& fullOrder)
{
    const RouteResult full = run(g, 0, 3);
    expect(full.visitOrder == fullOrder, name + ": visit order from A");
    expect(full.visitedVertices == 11, name + ": visitedVertices == 11");
    expect(full.visitedVertices == static_cast<int>(full.visitOrder.size()),
           name + ": visitedVertices == visitOrder.size()");
    expect(full.examinedEdges == 24, name + ": 12 edges examined from both ends");
    expect(full.executionTimeUs >= 0.0, name + ": execution time is nonnegative");

    // Whole component is processed regardless of the destination.
    expect(run(g, 0, 1).visitOrder == fullOrder, name + ": visit order independent of destination");

    // A -> L: isolated destination.
    const RouteResult toL = run(g, 0, 11);
    checkUnreachable(name + " A->L", toL);
    expect(toL.visitOrder == fullOrder, name + " A->L: component still explored");

    // L as origin: only itself, no edges.
    const RouteResult fromL = run(g, 11, 0);
    checkUnreachable(name + " L->A", fromL);
    expect(fromL.visitOrder == Path{11} && fromL.examinedEdges == 0,
           name + " L->A: only L visited");

    // L -> L.
    checkRoute(name + " L->L", run(g, 11, 11), Path{11}, 0);

    // A -> A.
    const RouteResult self = run(g, 0, 0);
    checkRoute(name + " A->A", self, Path{0}, 0);
    expect(self.visitOrder == fullOrder, name + " A->A: still explores component");

    // Invalid IDs.
    expectThrows<std::out_of_range>([&] { run(g, -1, 0); }, name + ": negative origin");
    expectThrows<std::out_of_range>([&] { run(g, 0, 12); }, name + ": destination past end");
    expectThrows<std::out_of_range>([&] { run(g, 12, 0); }, name + ": origin past end");
    expectThrows<std::out_of_range>([&] { run(g, 0, -1); }, name + ": negative destination");

    // Path endpoints and edge validity for every reachable pair.
    for (VertexId o = 0; o < 11; ++o) {
        for (VertexId d = 0; d < 11; ++d) {
            const RouteResult r = run(g, o, d);
            expect(r.reachable && r.path.front() == o && r.path.back() == d,
                   name + ": path endpoints for every pair in the component");
            int sum = 0;
            for (std::size_t i = 1; i < r.path.size(); ++i) {
                bool found = false;
                for (const auto& e : g.neighbors(r.path[i - 1])) {
                    if (e.to == r.path[i]) { sum += e.weight; found = true; }
                }
                expect(found, name + ": consecutive path vertices are adjacent");
            }
            expect(sum == r.totalDistance, name + ": totalDistance equals sum of edge weights");
        }
    }
}

void checkBfs(const Graph& g)
{
    const Algorithm run = campusroute::bfs;
    checkCommon("BFS", run, g, Path{0, 1, 2, 4, 3, 6, 5, 7, 9, 8, 10});
    checkRoute("BFS A->D", run(g, 0, 3), Path{0, 2, 3}, 100);
    checkRoute("BFS A->E", run(g, 0, 4), Path{0, 1, 4}, 300);

    // BFS minimizes the number of connections: compare with the known minima.
    expect(run(g, 0, 10).connections == 5, "BFS A->K: 5 connections (A-B-E-F-J-K)");
}

void checkDfs(const Graph& g)
{
    const Algorithm run = campusroute::dfs;
    checkCommon("DFS", run, g, Path{0, 1, 4, 3, 2, 6, 7, 8, 9, 5, 10});
    checkRoute("DFS A->D", run(g, 0, 3), Path{0, 1, 4, 3}, 350);
    checkRoute("DFS A->E", run(g, 0, 4), Path{0, 1, 4}, 300);
}

void checkSmallGraphs()
{
    // Cycle plus a branch: marking on discovery must prevent repeats.
    Graph g({"A", "B", "C", "D"});
    g.addUndirectedEdge(0, 1, 1);
    g.addUndirectedEdge(0, 2, 1);
    g.addUndirectedEdge(1, 2, 1);
    g.addUndirectedEdge(2, 3, 1);
    expect(campusroute::bfs(g, 0, 3).visitOrder == Path({0, 1, 2, 3}), "BFS on cycle: no repeats");
    expect(campusroute::dfs(g, 0, 3).visitOrder == Path({0, 1, 2, 3}), "DFS on cycle: no repeats");
    checkRoute("BFS cycle A->D", campusroute::bfs(g, 0, 3), Path{0, 2, 3}, 2);
    checkRoute("DFS cycle A->D", campusroute::dfs(g, 0, 3), Path{0, 1, 2, 3}, 3);

    // Zero-weight edge and single-vertex graph.
    Graph zero({"A", "B"});
    zero.addUndirectedEdge(0, 1, 0);
    checkRoute("BFS zero weight", campusroute::bfs(zero, 0, 1), Path{0, 1}, 0);
    Graph single({"A"});
    checkRoute("DFS single vertex", campusroute::dfs(single, 0, 0), Path{0}, 0);
}

} // namespace

int main()
{
    const Graph campus = campusroute::makeCampusGraph();
    checkBfs(campus);
    checkDfs(campus);
    checkSmallGraphs();

    if (failures != 0) {
        std::cerr << failures << " traversal check(s) failed." << std::endl;
        return 1;
    }
    std::cout << "Traversal checks passed." << std::endl;
    return 0;
}
