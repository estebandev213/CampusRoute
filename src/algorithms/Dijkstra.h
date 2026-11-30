#pragma once
#include "core/Graph.h"
#include "core/RouteResult.h"

namespace campusroute {

// Greedy shortest path with a min-priority queue and lazy deletion.
// Processes the full reachable component; ties use the lower vertex ID.
// Throws std::out_of_range on invalid IDs, overflow_error if the result
// cannot be represented by RouteResult::totalDistance.
RouteResult dijkstra(const Graph& graph, VertexId origin, VertexId destination);

} // namespace campusroute
