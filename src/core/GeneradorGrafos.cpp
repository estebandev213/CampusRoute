#include "core/GeneradorGrafos.h"

#include <limits>
#include <random>
#include <stdexcept>
#include <utility>

namespace campusroute {
namespace {

int generarPeso(std::mt19937& motor)
{
    constexpr std::uint64_t rango = 100;
    constexpr std::uint64_t totalValores = std::uint64_t{std::mt19937::max()} + 1;
    constexpr std::uint64_t limite = totalValores - totalValores % rango;
    // El rechazo evita el sesgo del módulo y fija la secuencia entre bibliotecas estándar.
    auto valor = motor();
    while (valor >= limite) {
        valor = motor();
    }
    return 1 + static_cast<int>(valor % rango);
}

} // namespace

Graph generarCuadricula(int filas, int columnas, std::uint32_t semilla)
{
    if (filas <= 0 || columnas <= 0) {
        throw std::invalid_argument("Las dimensiones de la cuadrícula deben ser positivas");
    }
    if (filas > std::numeric_limits<VertexId>::max() / columnas) {
        throw std::length_error("La cuadrícula supera el rango de VertexId");
    }

    const int cantidadVertices = filas * columnas;
    std::vector<std::string> nombres;
    nombres.reserve(cantidadVertices);
    for (VertexId vertice = 0; vertice < cantidadVertices; ++vertice) {
        nombres.push_back(std::to_string(vertice));
    }
    Graph grafo(std::move(nombres));
    std::mt19937 motor(semilla);

    // Añadimos solo hacia la derecha y abajo: Graph registra ambas direcciones.
    for (int fila = 0; fila < filas; ++fila) {
        for (int columna = 0; columna < columnas; ++columna) {
            const VertexId actual = fila * columnas + columna;
            if (columna + 1 < columnas) {
                grafo.addUndirectedEdge(actual, actual + 1, generarPeso(motor));
            }
            if (fila + 1 < filas) {
                grafo.addUndirectedEdge(actual, actual + columnas, generarPeso(motor));
            }
        }
    }
    return grafo;
}

} // namespace campusroute
