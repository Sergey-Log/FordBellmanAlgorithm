#pragma once
#ifndef FORDBELLMAN_H
#define FORDBELLMAN_H

#include "Graph.h"
#include <string>
#include <vector>
#include <climits> // для INT_MAX

class FordBellman {
public:
    static std::vector<int> findShortestPaths(const Graph& graph, int source, std::string& error);
};

#endif // FORDBELLMAN_H
