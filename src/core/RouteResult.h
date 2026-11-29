#pragma once

#include <vector>
#include "core/Graph.h"

namespace campusroute {

struct RouteResult {
    bool reachable = false;
    std::vector<VertexId> path;
    std::vector<VertexId> visitOrder;
    int totalDistance = 0; // meaningful only when reachable is true
    int connections = 0;
    int visitedVertices = 0;
    int examinedEdges = 0; // adjacency entries examined
    double executionTimeUs = 0.0; // algorithm execution only
};

} // namespace campusroute
