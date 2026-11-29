#pragma once

#include "core/Graph.h"
#include "core/RouteResult.h"

namespace campusroute {

// Pending implementation: min-priority queue, nonnegative weights.
RouteResult dijkstra(const Graph& graph, VertexId origin, VertexId destination);

} // namespace campusroute
