#include "algorithms/BFS.h"
#include "algorithms/DFS.h"
#include "algorithms/Dijkstra.h"

#include <array>
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace campusroute;

int main()
{
    constexpr int maximo = std::numeric_limits<int>::max();
    Graph grafo({"A", "B", "C", "D"});
    grafo.addUndirectedEdge(0, 1, maximo);
    grafo.addUndirectedEdge(1, 2, 0);
    grafo.addUndirectedEdge(2, 3, 1);
    for (const auto algoritmo : std::array{bfs, dfs, dijkstra}) {
        const auto ruta = algoritmo(grafo, 0, 2);
        if (!ruta.reachable || ruta.totalDistance != maximo || ruta.connections != 2
            || ruta.examinedEdges != 6 || ruta.visitedVertices != 4) {
            std::cerr << "La distancia máxima y el peso cero deben ser válidos.\n";
            return 1;
        }
        try {
            algoritmo(grafo, 0, 3);
            std::cerr << "Se aceptó una distancia fuera de rango.\n";
            return 1;
        } catch (const std::overflow_error&) {
            // Cada algoritmo debe rechazar la ruta que supera el rango del resultado.
        }
    }
}
