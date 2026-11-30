#pragma once

#include "core/Graph.h"
#include "core/RouteResult.h"

namespace campusroute {

// FIFO queue, mark on discovery. Minimizes the number of connections.
// Processes the whole component reachable from `origin`; visitOrder is the
// queue-extraction order. Throws std::out_of_range for invalid IDs.
RouteResult bfs(const Graph& graph, VertexId origin, VertexId destination);

} // namespace campusroute
