#include "core/Graph.h"

#include <algorithm>
#include <array>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

using campusroute::Edge;
using campusroute::Graph;
using campusroute::VertexId;

int failures = 0;

struct ExpectedEdge {
    VertexId from;
    VertexId to;
    int weight;
};

void expect(bool condition, const std::string& message)
{
    if (!condition) {
        std::cerr << "FAIL: " << message << std::endl;
        ++failures;
    }
}

template <typename Exception, typename Operation>
void expectThrows(Operation operation, const std::string& message)
{
    try {
        operation();
        std::cerr << "FAIL: " << message << " (no exception)" << std::endl;
        ++failures;
    } catch (const Exception&) {
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << message << " (unexpected exception: "
                  << error.what() << ")" << std::endl;
        ++failures;
    } catch (...) {
        std::cerr << "FAIL: " << message << " (unexpected exception type)"
                  << std::endl;
        ++failures;
    }
}

const Edge* edgeTo(const Graph& graph, VertexId from, VertexId to)
{
    if (!graph.contains(from)) {
        return nullptr;
    }

    const auto& neighbors = graph.neighbors(from);
    const auto found = std::find_if(
        neighbors.begin(), neighbors.end(),
        [to](const Edge& edge) { return edge.to == to; });
    return found == neighbors.end() ? nullptr : &*found;
}

void checkCampusGraph()
{
    const Graph graph = campusroute::makeCampusGraph();
    constexpr std::array<const char*, 12> places{{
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
    }};
    constexpr std::array<ExpectedEdge, 12> expectedEdges{{
        {0, 1, 150},
        {0, 2, 50},
        {1, 4, 150},
        {2, 3, 50},
        {2, 6, 70},
        {3, 4, 50},
        {4, 5, 80},
        {5, 9, 90},
        {6, 7, 60},
        {7, 8, 80},
        {8, 9, 100},
        {9, 10, 60},
    }};

    expect(graph.size() == places.size(), "campus has 12 vertices");
    for (std::size_t id = 0; id < places.size(); ++id) {
        expect(graph.name(static_cast<VertexId>(id)) == places[id],
               "vertex name matches docs/campus.md");
    }

    std::size_t adjacencyEntries = 0;
    for (std::size_t id = 0; id < graph.size(); ++id) {
        const VertexId vertex = static_cast<VertexId>(id);
        const auto& neighbors = graph.neighbors(vertex);
        adjacencyEntries += neighbors.size();

        VertexId previous = -1;
        for (const Edge& edge : neighbors) {
            expect(edge.to > previous, "neighbors are sorted and unique by ID");
            previous = edge.to;
            expect(edge.weight >= 0, "campus edge weights are nonnegative");
            expect(graph.contains(edge.to), "campus edge endpoint is valid");

            const Edge* reverse = edgeTo(graph, edge.to, vertex);
            expect(reverse != nullptr, "every campus edge has a reverse entry");
            if (reverse != nullptr) {
                expect(reverse->weight == edge.weight,
                       "reverse entries preserve the edge weight");
            }
        }
    }

    for (const ExpectedEdge& expected : expectedEdges) {
        const Edge* edge = edgeTo(graph, expected.from, expected.to);
        expect(edge != nullptr, "documented campus connection exists");
        if (edge != nullptr) {
            expect(edge->weight == expected.weight,
                   "documented campus connection has the right distance");
        }
    }
    expect(adjacencyEntries == expectedEdges.size() * 2,
           "12 undirected edges create exactly 24 adjacency entries");
    expect(graph.neighbors(11).empty(), "L remains isolated");
    expect(!graph.contains(-1) && !graph.contains(12),
           "contains rejects IDs outside the graph");

    expectThrows<std::out_of_range>(
        [&graph] { (void)graph.name(-1); }, "name rejects a negative ID");
    expectThrows<std::out_of_range>(
        [&graph] { (void)graph.name(12); }, "name rejects an ID past the end");
    expectThrows<std::out_of_range>(
        [&graph] { (void)graph.neighbors(-1); },
        "neighbors rejects a negative ID");
    expectThrows<std::out_of_range>(
        [&graph] { (void)graph.neighbors(12); },
        "neighbors rejects an ID past the end");
}

void checkGraphMutationAndValidation()
{
    Graph graph({"A", "B", "C"});
    graph.addUndirectedEdge(0, 2, 20);
    graph.addUndirectedEdge(0, 1, 10);

    const auto& zeroNeighbors = graph.neighbors(0);
    expect(zeroNeighbors.size() == 2, "both inserted neighbors are present");
    if (zeroNeighbors.size() == 2) {
        expect(zeroNeighbors[0].to == 1 && zeroNeighbors[1].to == 2,
               "out-of-order insertions are kept sorted");
    }

    const Edge* zeroToOne = edgeTo(graph, 0, 1);
    const Edge* oneToZero = edgeTo(graph, 1, 0);
    expect(zeroToOne != nullptr && oneToZero != nullptr,
           "inserted edge is stored in both directions");
    if (zeroToOne != nullptr && oneToZero != nullptr) {
        expect(zeroToOne->weight == 10 && oneToZero->weight == 10,
               "both directions keep the same weight");
    }

    expectThrows<std::invalid_argument>(
        [&graph] { graph.addUndirectedEdge(0, 1, 10); },
        "duplicate edge is rejected");
    expectThrows<std::invalid_argument>(
        [&graph] { graph.addUndirectedEdge(1, 0, 10); },
        "reverse duplicate edge is rejected");
    expectThrows<std::invalid_argument>(
        [&graph] { graph.addUndirectedEdge(1, 2, -1); },
        "negative weight is rejected");
    expectThrows<std::invalid_argument>(
        [&graph] { graph.addUndirectedEdge(2, 2, 5); },
        "self-loop is rejected");
    expectThrows<std::out_of_range>(
        [&graph] { graph.addUndirectedEdge(-1, 1, 5); },
        "invalid source ID is rejected");
    expectThrows<std::out_of_range>(
        [&graph] { graph.addUndirectedEdge(0, 3, 5); },
        "invalid destination ID is rejected");

    expect(graph.neighbors(0).size() == 2
               && graph.neighbors(1).size() == 1
               && graph.neighbors(2).size() == 1,
           "rejected edges leave the graph unchanged");
}

} // namespace

int main()
{
    checkCampusGraph();
    checkGraphMutationAndValidation();

    if (failures != 0) {
        std::cerr << failures << " graph model check(s) failed." << std::endl;
        return 1;
    }

    std::cout << "Graph model checks passed." << std::endl;
    return 0;
}
