#pragma once
#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <utility>

class Graph {
public:
    // Конструктор с проверкой входных данных
    explicit Graph(int vertices = 0);

    // Добавление ребра с проверкой границ
    void addEdge(int u, int v, int weight);

    // Получение списка ребер
    const std::vector<std::pair<std::pair<int, int>, int>>& getEdges() const;

    // Получение количества вершин
    int getVerticesCount() const;

    // Изменение размера графа
    void resize(int newSize);

    // Очистка графа
    void clear();

private:
    int V;  // Количество вершин
    std::vector<std::pair<std::pair<int, int>, int>> edges;  // Список ребер
};

#endif // GRAPH_H
