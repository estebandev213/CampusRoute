#include "algorithms/Dijkstra.h"
#include "algorithms/PathUtils.h"

#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace campusroute {

RouteResult dijkstra(const Graph& grafo, VertexId origen, VertexId destino)
{
    detail::validateEndpoints(grafo, origen, destino);
    const detail::Stopwatch cronometro;
    RouteResult resultado;
    const auto cantidadVertices = grafo.size();
    using Distancia = long long;
    constexpr Distancia infinito = std::numeric_limits<Distancia>::max();
    using Entrada = std::pair<Distancia, VertexId>;

    std::vector<Distancia> distancia(cantidadVertices, infinito);
    std::vector<VertexId> predecesor(cantidadVertices, detail::kNoVertex);
    std::vector<bool> fijado(cantidadVertices, false);
    // En caso de empate, elegimos el vértice con menor ID.
    std::priority_queue<Entrada, std::vector<Entrada>, std::greater<Entrada>> cola;
    distancia[origen] = 0;
    cola.emplace(0, origen);

    // Recorremos toda la componente alcanzable, incluso si llegamos al destino.
    while (!cola.empty()) {
        // Extraemos la entrada de menor distancia tentativa.
        const auto [costo, actual] = cola.top();
        cola.pop();
        // Ignoramos entradas desactualizadas o vértices ya fijados.
        if (costo != distancia[actual] || fijado[actual]) {
            continue;
        }
        fijado[actual] = true;
        resultado.visitOrder.push_back(actual);

        for (const auto& arista : grafo.neighbors(actual)) {
            ++resultado.examinedEdges;
            const auto vecino = arista.to;
            if (fijado[vecino]) {
                continue;
            }
            if (costo > infinito - arista.weight) {
                throw std::overflow_error("La distancia supera el rango permitido");
            }
            // Relajamos la arista si encontramos una distancia menor.
            const Distancia nuevoCosto = costo + arista.weight;
            if (nuevoCosto < distancia[vecino]) {
                distancia[vecino] = nuevoCosto;
                predecesor[vecino] = actual;
                cola.emplace(nuevoCosto, vecino);
            }
        }
    }

    // Reconstruimos la ruta siguiendo los predecesores desde el destino.
    if (fijado[destino]) {
        if (distancia[destino] > std::numeric_limits<int>::max()) {
            throw std::overflow_error("La ruta supera el rango de distancia de RouteResult");
        }
        resultado.reachable = true;
        resultado.totalDistance = static_cast<int>(distancia[destino]);
        for (VertexId vecino = destino; vecino != origen; vecino = predecesor[vecino]) {
            resultado.path.push_back(vecino);
        }
        resultado.path.push_back(origen);
        std::reverse(resultado.path.begin(), resultado.path.end());
        resultado.connections = static_cast<int>(resultado.path.size() - 1);
    }
    resultado.visitedVertices = static_cast<int>(resultado.visitOrder.size());
    resultado.executionTimeUs = cronometro.elapsedUs();
    return resultado;
}

} // namespace campusroute
