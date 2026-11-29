#pragma once

#include "core/Graph.h"
#include "core/RouteResult.h"

namespace campusroute {

// Pending implementation: FIFO queue, mark on discovery.
RouteResult bfs(const Graph& graph, VertexId origin, VertexId destination);

} // namespace campusroute
