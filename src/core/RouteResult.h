#pragma once

#include <cstddef>
#include <vector>
#include "core/Graph.h"

namespace campusroute {

struct RouteResult {
    bool reachable = false;
    std::vector<VertexId> path;
    std::vector<VertexId> visitOrder;
    int totalDistance = 0; // Solo tiene significado si reachable es true.
    int connections = 0;
    int visitedVertices = 0;
    std::size_t examinedEdges = 0; // Entradas de adyacencia examinadas.
    double executionTimeUs = 0.0; // Tiempo interno del algoritmo.
};

} // namespace campusroute
