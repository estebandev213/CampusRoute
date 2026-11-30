#pragma once

#include "core/Graph.h"
#include "core/RouteResult.h"

namespace campusroute {

// DFS iterativo: pila de estados con el siguiente vecino por explorar.
// Marca al descubrir y no garantiza una ruta óptima.
// Recorre toda la componente alcanzable; rechaza IDs inválidos.
RouteResult dfs(const Graph& grafo, VertexId origen, VertexId destino);

} // namespace campusroute
