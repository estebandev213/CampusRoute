#include "algorithms/BFS.h"

#include <cstddef>
#include <queue>
#include <vector>

#include "algorithms/PathUtils.h"

namespace campusroute {

RouteResult bfs(const Graph& grafo, VertexId origen, VertexId destino)
{
    detail::validateEndpoints(grafo, origen, destino);

    RouteResult resultado;
    const detail::Stopwatch cronometro;

    const std::size_t cantidadVertices = grafo.size();
    std::vector<bool> descubierto(cantidadVertices, false);
    std::vector<VertexId> predecesor(cantidadVertices, detail::kNoVertex);
    std::vector<int> pesoAnterior(cantidadVertices, 0);
    std::queue<VertexId> cola;

    // Marcamos al descubrir para no encolar dos veces el mismo vértice.
    descubierto[static_cast<std::size_t>(origen)] = true;
    cola.push(origen);

    // Recorremos toda la componente alcanzable, incluso si encontramos el destino.
    while (!cola.empty()) {
        const VertexId actual = cola.front();
        cola.pop();
        resultado.visitOrder.push_back(actual); // Registramos el orden de extracción de la cola.

        for (const Edge& arista : grafo.neighbors(actual)) { // Vecinos en orden ascendente de ID.
            ++resultado.examinedEdges;
            const std::size_t vecino = static_cast<std::size_t>(arista.to);
            if (descubierto[vecino]) {
                continue;
            }
            // Guardamos el camino al descubrir un vecino.
            descubierto[vecino] = true;
            predecesor[vecino] = actual;
            pesoAnterior[vecino] = arista.weight;
            cola.push(arista.to); // Encolamos el vecino.
        }
    }

    detail::buildRoute(predecesor, pesoAnterior, descubierto, origen, destino, resultado);
    resultado.visitedVertices = static_cast<int>(resultado.visitOrder.size());
    resultado.executionTimeUs = cronometro.elapsedUs();
    return resultado;
}

} // namespace campusroute
