#include "algorithms/BFS.h"
#include "algorithms/DFS.h"
#include "algorithms/Dijkstra.h"
#include "core/Graph.h"

#include <iostream>
#include <stdexcept>
#include <string>

using namespace campusroute;

int main(int argc, char** argv)
{
    if (argc != 4) {
        std::cerr << "Uso: campusroute_cli bfs|dfs|dijkstra A L\n";
        return 2;
    }
    try {
        const Graph grafo = makeCampusGraph();
        const auto leerVertice = [&grafo](const std::string& entrada) -> VertexId {
            if (entrada.size() != 1 || !grafo.contains(entrada.front() - 'A')) {
                throw std::invalid_argument("El vértice debe ser una letra de A a L");
            }
            return entrada.front() - 'A';
        };
        const auto origen = leerVertice(argv[2]);
        const auto destino = leerVertice(argv[3]);
        const std::string algoritmo = argv[1];
        RouteResult resultado;
        if (algoritmo == "bfs") {
            resultado = bfs(grafo, origen, destino);
        } else if (algoritmo == "dfs") {
            resultado = dfs(grafo, origen, destino);
        } else if (algoritmo == "dijkstra") {
            resultado = dijkstra(grafo, origen, destino);
        } else {
            throw std::invalid_argument("Algoritmo desconocido");
        }
        std::cout << "CampusRoute | " << algoritmo << " | " << argv[2] << " -> " << argv[3] << '\n';
        if (resultado.reachable) {
            std::cout << "Ruta: " << char('A' + resultado.path.front());
            for (std::size_t paso = 1; paso < resultado.path.size(); ++paso) {
                std::cout << " -> " << char('A' + resultado.path[paso]);
            }
            std::cout << "\nDistancia: " << resultado.totalDistance
                      << " m\nConexiones: " << resultado.connections << '\n';
        } else {
            std::cout << "Destino inalcanzable\n";
        }
        std::cout << "Orden de visita:";
        for (auto vertice : resultado.visitOrder) {
            std::cout << ' ' << char('A' + vertice);
        }
        std::cout << "\nVértices visitados: " << resultado.visitedVertices
                  << "\nEntradas de adyacencia examinadas: " << resultado.examinedEdges
                  << "\nTiempo: " << resultado.executionTimeUs << " us\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 2;
    }
}
