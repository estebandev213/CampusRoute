#include "algorithms/BFS.h"
#include "core/GeneradorGrafos.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace campusroute;

namespace {

void comprobar(bool condicion, const char* mensaje)
{
    if (!condicion) {
        throw std::runtime_error(mensaje);
    }
}

template <typename Excepcion>
void comprobarDimensionesInvalidas(int filas, int columnas)
{
    try {
        generarCuadricula(filas, columnas, 42);
    } catch (const Excepcion&) {
        return;
    }
    throw std::runtime_error("El generador aceptó dimensiones fuera de rango");
}

void verificarCuadricula(int filas, int columnas, std::size_t aristas)
{
    const Graph grafo = generarCuadricula(filas, columnas, 42);
    const Graph copia = generarCuadricula(filas, columnas, 42);
    const Graph otraSemilla = generarCuadricula(filas, columnas, 43);
    const int cantidadVertices = filas * columnas;
    comprobar(grafo.size() == static_cast<std::size_t>(cantidadVertices), "Cantidad de vértices");

    std::size_t entradas = 0;
    bool pesosDiferentes = false;
    for (VertexId actual = 0; actual < cantidadVertices; ++actual) {
        const auto& vecinos = grafo.neighbors(actual);
        const auto& vecinosCopia = copia.neighbors(actual);
        const auto& vecinosOtraSemilla = otraSemilla.neighbors(actual);
        comprobar(vecinos.size() == vecinosCopia.size() && vecinos.size() == vecinosOtraSemilla.size(),
                  "El grado de los vértices es reproducible");
        entradas += vecinos.size();
        VertexId anterior = -1;
        for (std::size_t indice = 0; indice < vecinos.size(); ++indice) {
            const auto& arista = vecinos[indice];
            comprobar(grafo.contains(arista.to) && arista.to > anterior, "IDs válidos y únicos");
            anterior = arista.to;
            const int distancia = std::abs(arista.to / columnas - actual / columnas)
                                + std::abs(arista.to % columnas - actual % columnas);
            comprobar(distancia == 1, "Solo se permite conectar vecinos de la cuadrícula");
            comprobar(arista.weight >= 1 && arista.weight <= 100, "Peso entre 1 y 100");
            comprobar(arista.to == vecinosCopia[indice].to
                      && arista.weight == vecinosCopia[indice].weight, "Igualdad con la misma semilla");
            comprobar(arista.to == vecinosOtraSemilla[indice].to, "Topología estable");
            pesosDiferentes |= arista.weight != vecinosOtraSemilla[indice].weight;

            const auto& vecinosDestino = grafo.neighbors(arista.to);
            const auto inversa = std::find_if(vecinosDestino.begin(), vecinosDestino.end(),
                [actual](const Edge& candidata) { return candidata.to == actual; });
            comprobar(inversa != vecinosDestino.end() && inversa->weight == arista.weight,
                      "Cada arista se registra en ambas direcciones con el mismo peso");
        }
    }
    comprobar(aristas == 0 || pesosDiferentes, "La semilla cambia los pesos");
    comprobar(entradas == 2 * aristas, "Cantidad de aristas");
    const auto ruta = bfs(grafo, 0, cantidadVertices - 1);
    comprobar(ruta.reachable && ruta.visitedVertices == cantidadVertices, "Conectividad");
    comprobar(ruta.examinedEdges == entradas, "Cantidad de adyacencias examinadas");
    comprobar(ruta.connections == filas + columnas - 2, "Distancia Manhattan");
}

} // namespace

int main()
{
    try {
        verificarCuadricula(10, 10, 180);
        verificarCuadricula(30, 30, 1740);
        verificarCuadricula(100, 100, 19800);
        verificarCuadricula(2, 5, 13);
        verificarCuadricula(1, 1, 0);
        comprobarDimensionesInvalidas<std::invalid_argument>(0, 4);
        comprobarDimensionesInvalidas<std::invalid_argument>(5, -1);
        comprobarDimensionesInvalidas<std::length_error>(std::numeric_limits<int>::max(), 2);
        const auto grafo = generarCuadricula(2, 2, 42);
        comprobar(grafo.neighbors(0)[0].weight == 43 && grafo.neighbors(0)[1].weight == 68,
                  "Los primeros pesos de la semilla 42 son estables");
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
