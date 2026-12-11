#include "core/Graph.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace campusroute {
namespace {

using NeighborList = std::vector<Edge>;

NeighborList::iterator findNeighbor(NeighborList& neighbors, VertexId to)
{
    return std::lower_bound(
        neighbors.begin(), neighbors.end(), to,
        [](const Edge& edge, VertexId vertex) { return edge.to < vertex; });
}

bool hasNeighbor(const NeighborList& neighbors, VertexId to)
{
    const auto position = std::lower_bound(
        neighbors.cbegin(), neighbors.cend(), to,
        [](const Edge& edge, VertexId vertex) { return edge.to < vertex; });
    return position != neighbors.cend() && position->to == to;
}

} // namespace

Graph::Graph(std::vector<std::string> names)
    : names_(std::move(names))
{
    if (names_.size() > static_cast<std::size_t>(std::numeric_limits<VertexId>::max())) {
        throw std::length_error("La cantidad de vértices supera el rango de VertexId");
    }
    adjacency_.resize(names_.size());
}

void Graph::addUndirectedEdge(VertexId from, VertexId to, int weight)
{
    if (!contains(from) || !contains(to)) {
        throw std::out_of_range("El ID del vértice está fuera del grafo");
    }
    if (from == to) {
        throw std::invalid_argument("El grafo no admite lazos");
    }
    if (weight < 0) {
        throw std::invalid_argument("El peso de la arista debe ser no negativo");
    }

    auto& fromNeighbors = adjacency_[static_cast<std::size_t>(from)];
    auto& toNeighbors = adjacency_[static_cast<std::size_t>(to)];

    if (hasNeighbor(fromNeighbors, to) || hasNeighbor(toNeighbors, from)) {
        throw std::invalid_argument("El grafo no admite aristas duplicadas");
    }

    // Reservamos ambas listas antes de insertar para evitar una arista a medias.
    fromNeighbors.reserve(fromNeighbors.size() + 1);
    toNeighbors.reserve(toNeighbors.size() + 1);

    const auto fromPosition = findNeighbor(fromNeighbors, to);
    const auto toPosition = findNeighbor(toNeighbors, from);
    fromNeighbors.insert(fromPosition, Edge{to, weight});
    toNeighbors.insert(toPosition, Edge{from, weight});
}

std::size_t Graph::size() const noexcept
{
    return names_.size();
}

bool Graph::contains(VertexId vertex) const noexcept
{
    return vertex >= 0 && static_cast<std::size_t>(vertex) < names_.size();
}

const std::string& Graph::name(VertexId vertex) const
{
    if (!contains(vertex)) {
        throw std::out_of_range("El ID del vértice está fuera del grafo");
    }
    return names_[static_cast<std::size_t>(vertex)];
}

const std::vector<Edge>& Graph::neighbors(VertexId vertex) const
{
    if (!contains(vertex)) {
        throw std::out_of_range("El ID del vértice está fuera del grafo");
    }
    return adjacency_[static_cast<std::size_t>(vertex)];
}

Graph makeCampusGraph()
{
    Graph graph({
        "Entrada principal",
        "Pabellón A",
        "Patio central",
        "Pabellón B",
        "Biblioteca",
        "Cafetería",
        "Laboratorios",
        "Auditorio",
        "Cancha deportiva",
        "Estacionamiento",
        "Administración",
        "Almacén aislado",
    });

    graph.addUndirectedEdge(0, 1, 150);
    graph.addUndirectedEdge(0, 2, 50);
    graph.addUndirectedEdge(1, 4, 150);
    graph.addUndirectedEdge(2, 3, 50);
    graph.addUndirectedEdge(2, 6, 70);
    graph.addUndirectedEdge(3, 4, 50);
    graph.addUndirectedEdge(4, 5, 80);
    graph.addUndirectedEdge(5, 9, 90);
    graph.addUndirectedEdge(6, 7, 60);
    graph.addUndirectedEdge(7, 8, 80);
    graph.addUndirectedEdge(8, 9, 100);
    graph.addUndirectedEdge(9, 10, 60);

    return graph;
}

} // namespace campusroute
