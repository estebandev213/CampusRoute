#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace campusroute {

using VertexId = int;

struct Edge {
    VertexId to;
    int weight; // meters, nonnegative
};

// Undirected weighted graph; neighbors are returned in ascending ID order.
class Graph {
public:
    explicit Graph(std::vector<std::string> names);
    void addUndirectedEdge(VertexId from, VertexId to, int weight);

    std::size_t size() const noexcept;
    bool contains(VertexId vertex) const noexcept;
    const std::string& name(VertexId vertex) const;
    const std::vector<Edge>& neighbors(VertexId vertex) const;

private:
    std::vector<std::string> names_;
    std::vector<std::vector<Edge>> adjacency_;
};

Graph makeCampusGraph();

} // namespace campusroute
