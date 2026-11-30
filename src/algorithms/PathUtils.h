#pragma once

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <stdexcept>
#include <vector>

#include "core/Graph.h"
#include "core/RouteResult.h"

namespace campusroute::detail {

constexpr VertexId kNoVertex = -1;

inline void validateEndpoints(const Graph& graph, VertexId origin, VertexId destination)
{
    if (!graph.contains(origin) || !graph.contains(destination)) {
        throw std::out_of_range("origin or destination is outside the graph");
    }
}

inline void buildRoute(const std::vector<VertexId>& predecessor,
                       const std::vector<int>& parentWeight,
                       const std::vector<bool>& discovered,
                       VertexId origin,
                       VertexId destination,
                       RouteResult& result)
{
    if (!discovered[static_cast<std::size_t>(destination)]) {
        result.reachable = false;
        result.path.clear();
        result.totalDistance = 0;
        result.connections = 0;
        return;
    }

    int distance = 0;
    for (VertexId v = destination; v != origin; v = predecessor[static_cast<std::size_t>(v)]) {
        result.path.push_back(v);
        distance += parentWeight[static_cast<std::size_t>(v)];
    }
    result.path.push_back(origin);
    std::reverse(result.path.begin(), result.path.end());

    result.reachable = true;
    result.totalDistance = distance;
    result.connections = static_cast<int>(result.path.size()) - 1;
}

class Stopwatch {
public:
    Stopwatch() : start_(std::chrono::steady_clock::now()) {}
    double elapsedUs() const
    {
        return std::chrono::duration<double, std::micro>(
                   std::chrono::steady_clock::now() - start_).count();
    }
private:
    std::chrono::steady_clock::time_point start_;
};

}
