#include "FordBellman.h"
#include "Graph.h"
#include <climits>
#include <string>
#include <vector>

std::vector<int> FordBellman::findShortestPaths(const Graph& graph,
                                                int source,
                                                std::string& error) {
    const int V = graph.getVerticesCount();

    // Проверка корректности исходной вершины
    if (source < 0 || source >= V) {
        error = "Invalid source vertex: must be between 0 and " + std::to_string(V-1);
        return std::vector<int>();
    }

    // Инициализация расстояний
    std::vector<int> dist(V, INT_MAX);
    dist[source] = 0;

    const auto& edges = graph.getEdges();
    bool changed = false;

    // Фаза релаксации (V-1 итераций)
    for (int i = 0; i < V - 1; ++i) {
        changed = false;
        for (const auto& edge : edges) {
            const int u = edge.first.first;
            const int v = edge.first.second;
            const int weight = edge.second;

            // Проверка на переполнение и релаксация
            if (dist[u] != INT_MAX && dist[v] > dist[u] + weight) {
                dist[v] = dist[u] + weight;
                changed = true;
            }
        }
        // Ранний выход если на итерации не было изменений
        if (!changed) break;
    }

    // Проверка на отрицательные циклы
    for (const auto& edge : edges) {
        const int u = edge.first.first;
        const int v = edge.first.second;
        const int weight = edge.second;

        if (dist[u] != INT_MAX && dist[v] > dist[u] + weight) {
            error = "Graph contains negative weight cycle";
            return std::vector<int>();
        }
    }
    error.clear();
    return dist;
}
