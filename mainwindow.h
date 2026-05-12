#pragma once
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <vector>
#include <utility>
#include "Graph.h"
#include "FordBellman.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addEdgeButton_clicked();
    void on_calculateButton_clicked();
    void on_vertexCountButton_clicked();
    void on_clearButton_clicked();

private:
    Ui::MainWindow *ui;
    Graph graph;
    int currentSourceVertex;
    std::vector<std::pair<std::pair<int, int>, int>> shortestPathEdges;

    void updateGraphDisplay();
    void drawGraph();
    void shortenLine(QLineF& line, float radius) const;
    void drawArrow(QGraphicsScene* scene, const QPointF& endPoint, double angle, const QColor& color) const;
    void addWeightLabel(QGraphicsScene* scene, const QLineF& line, int weight) const;
    std::vector<std::pair<std::pair<int, int>, int>> findShortestPathEdges(
        const Graph& graph, int source, const std::vector<int>& distances);
};

#endif // MAINWINDOW_H
