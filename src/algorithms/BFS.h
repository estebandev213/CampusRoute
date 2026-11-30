#pragma once

#include "core/Graph.h"
#include "core/RouteResult.h"

namespace campusroute {

// Cola FIFO: minimiza el número de conexiones.
// Recorre toda la componente alcanzable y registra el orden de extracción.
// Lanza std::out_of_range si los identificadores son inválidos.
RouteResult bfs(const Graph& grafo, VertexId origen, VertexId destino);

} // namespace campusroute
