#pragma once

#include "core/Graph.h"
#include "core/RouteResult.h"

namespace campusroute {

// Iterative DFS: stack of (vertex, next neighbor index), mark on discovery.
// Does not guarantee an optimal route. Processes the whole reachable
// component; visitOrder is the discovery order. Throws std::out_of_range for
// invalid IDs.
RouteResult dfs(const Graph& graph, VertexId origin, VertexId destination);

} // namespace campusroute
