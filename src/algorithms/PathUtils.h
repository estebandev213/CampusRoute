#pragma once

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

#include "core/Graph.h"
#include "core/RouteResult.h"

namespace campusroute::detail {

constexpr VertexId kNoVertex = -1;

inline void validateEndpoints(const Graph& grafo, VertexId origen, VertexId destino)
{
    if (!grafo.contains(origen) || !grafo.contains(destino)) {
        throw std::out_of_range("El origen o el destino está fuera del grafo");
    }
}

inline void buildRoute(const std::vector<VertexId>& predecesor,
                       const std::vector<int>& pesoAnterior,
                       const std::vector<bool>& descubierto,
                       VertexId origen,
                       VertexId destino,
                       RouteResult& resultado)
{
    if (!descubierto[static_cast<std::size_t>(destino)]) {
        return;
    }

    int distancia = 0;
    for (VertexId actual = destino; actual != origen; actual = predecesor[actual]) {
        const int peso = pesoAnterior[actual];
        if (distancia > std::numeric_limits<int>::max() - peso) {
            throw std::overflow_error("La ruta supera el rango de distancia de RouteResult");
        }
        distancia += peso;
        resultado.path.push_back(actual);
    }
    resultado.path.push_back(origen);
    std::reverse(resultado.path.begin(), resultado.path.end());

    resultado.reachable = true;
    resultado.totalDistance = distancia;
    resultado.connections = static_cast<int>(resultado.path.size() - 1);
}

class Stopwatch {
public:
    Stopwatch() : start_(std::chrono::steady_clock::now()) {}
    double elapsedUs() const
    {
        return std::chrono::duration<double, std::micro>(
                   std::chrono::steady_clock::now() - start_).count();
    }
private:
    std::chrono::steady_clock::time_point start_;
};

}
