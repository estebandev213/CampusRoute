#pragma once
#include "core/Graph.h"
#include "core/RouteResult.h"

namespace campusroute {

// Camino de menor distancia mediante estrategia voraz y Min-Heap.
// Recorre toda la componente alcanzable; desempata por menor ID.
// Lanza excepciones si los IDs son inválidos o la distancia no cabe en RouteResult.
RouteResult dijkstra(const Graph& grafo, VertexId origen, VertexId destino);

} // namespace campusroute
