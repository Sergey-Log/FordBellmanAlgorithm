#include "Graph.h"
#include <algorithm> // Для remove_if
#include <stdexcept>

Graph::Graph(int vertices) : V(vertices) {
    if (vertices < 0) {
        throw std::invalid_argument("Number of vertices cannot be negative");
    }
}

void Graph::addEdge(int u, int v, int weight) {
    if (u < 0 || u >= V || v < 0 || v >= V) {
        throw std::out_of_range("Vertex index out of range");
    }
    edges.emplace_back(std::make_pair(u, v), weight);
}

const std::vector<std::pair<std::pair<int, int>, int>>& Graph::getEdges() const {
    return edges;
}

int Graph::getVerticesCount() const {
    return V;
}

void Graph::resize(int newSize) {
    if (newSize < 0) {
        throw std::invalid_argument("Number of vertices cannot be negative");
    }

    if (newSize < V) {
        edges.erase(
            std::remove_if(edges.begin(), edges.end(),
                           [newSize](const auto& edge) {
                               return edge.first.first >= newSize || edge.first.second >= newSize;
                           }),
            edges.end());
    }

    V = newSize;
}

void Graph::clear() {
    edges.clear();
    V = 0;
}
