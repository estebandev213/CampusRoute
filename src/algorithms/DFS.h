#pragma once

#include "core/Graph.h"
#include "core/RouteResult.h"

namespace campusroute {

// Pending implementation: stack of (vertex, next neighbor index).
RouteResult dfs(const Graph& graph, VertexId origin, VertexId destination);

} // namespace campusroute
