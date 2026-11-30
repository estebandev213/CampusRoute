#include "algorithms/DFS.h"

#include <cstddef>
#include <utility>
#include <vector>

#include "algorithms/PathUtils.h"

namespace campusroute {

RouteResult dfs(const Graph& grafo, VertexId origen, VertexId destino)
{
    detail::validateEndpoints(grafo, origen, destino);

    RouteResult resultado;
    const detail::Stopwatch cronometro;

    const std::size_t cantidadVertices = grafo.size();
    std::vector<bool> descubierto(cantidadVertices, false);
    std::vector<VertexId> predecesor(cantidadVertices, detail::kNoVertex);
    std::vector<int> pesoAnterior(cantidadVertices, 0);

    // Cada estado guarda el vértice y el índice del siguiente vecino.
    std::vector<std::pair<VertexId, std::size_t>> pila;

    descubierto[static_cast<std::size_t>(origen)] = true;
    resultado.visitOrder.push_back(origen); // Registramos el orden de descubrimiento.
    pila.emplace_back(origen, 0);

    // Recorremos toda la componente alcanzable, incluso si encontramos el destino.
    while (!pila.empty()) {
        auto& estado = pila.back();
        const std::vector<Edge>& vecinos = grafo.neighbors(estado.first);

        if (estado.second >= vecinos.size()) {
            pila.pop_back(); // Retrocedemos cuando no quedan vecinos.
            continue;
        }

        const Edge& arista = vecinos[estado.second++]; // Vecinos en orden ascendente de ID.
        ++resultado.examinedEdges;
        const std::size_t vecino = static_cast<std::size_t>(arista.to);
        if (descubierto[vecino]) {
            continue;
        }

        // Avanzamos hacia un vecino no descubierto.
        descubierto[vecino] = true;
        predecesor[vecino] = estado.first;
        pesoAnterior[vecino] = arista.weight;
        resultado.visitOrder.push_back(arista.to);
        // Apilamos el vecino y su siguiente índice por explorar.
        pila.emplace_back(arista.to, 0); // No volvemos a usar el estado anterior.
    }

    detail::buildRoute(predecesor, pesoAnterior, descubierto, origen, destino, resultado);
    resultado.visitedVertices = static_cast<int>(resultado.visitOrder.size());
    resultado.executionTimeUs = cronometro.elapsedUs();
    return resultado;
}

} // namespace campusroute
