#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QIntValidator>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QPen>
#include <QBrush>
#include <QFont>
#include <cmath>
#include <algorithm>
#include <climits>

const int VERTEX_RADIUS = 20;
const QColor VERTEX_COLOR = QColor(100, 150, 255);
const QColor EDGE_COLOR = QColor(70, 70, 70);
const QColor NEGATIVE_EDGE_COLOR = Qt::red;
const QColor SHORTEST_PATH_COLOR = QColor(40, 180, 40);
const QColor SOURCE_VERTEX_COLOR = QColor(255, 150, 50);

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    graph(5),
    currentSourceVertex(-1)
{
    ui->setupUi(this);

    // Настройка валидаторов
    ui->vertexCountEdit->setText("5");
    ui->vertexCountEdit->setValidator(new QIntValidator(1, 100, this));
    ui->fromVertexEdit->setValidator(new QIntValidator(0, 99, this));
    ui->toVertexEdit->setValidator(new QIntValidator(0, 99, this));
    ui->weightEdit->setValidator(new QIntValidator(-1000, 1000, this));
    ui->sourceVertexEdit->setValidator(new QIntValidator(0, 99, this));

    // Настройка сцены
    QGraphicsScene *scene = new QGraphicsScene(this);
    ui->graphicsView->setScene(scene);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);

    updateGraphDisplay();
    drawGraph();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_addEdgeButton_clicked()
{
    if (ui->fromVertexEdit->text().isEmpty() ||
        ui->toVertexEdit->text().isEmpty() ||
        ui->weightEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Все поля должны быть заполнены!");
        return;
    }

    bool ok1, ok2, ok3;
    int u = ui->fromVertexEdit->text().toInt(&ok1);
    int v = ui->toVertexEdit->text().toInt(&ok2);
    int weight = ui->weightEdit->text().toInt(&ok3);

    if (!ok1 || !ok2 || !ok3) {
        QMessageBox::warning(this, "Ошибка", "Некорректные значения!");
        return;
    }

    try {
        graph.addEdge(u, v, weight);
        updateGraphDisplay();
        drawGraph();
        ui->fromVertexEdit->clear();
        ui->toVertexEdit->clear();
        ui->weightEdit->clear();
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка", e.what());
    }
}

void MainWindow::on_calculateButton_clicked()
{
    if (ui->sourceVertexEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Укажите исходную вершину!");
        return;
    }

    bool ok;
    int source = ui->sourceVertexEdit->text().toInt(&ok);
    if (!ok || source < 0 || source >= graph.getVerticesCount()) {
        QMessageBox::warning(this, "Ошибка", "Некорректная исходная вершина!");
        return;
    }

    std::string error;
    auto distances = FordBellman::findShortestPaths(graph, source, error);

    if (!error.empty()) {
        QMessageBox::critical(this, "Ошибка", QString::fromStdString(error));
        return;
    }

    currentSourceVertex = source;
    shortestPathEdges = findShortestPathEdges(graph, source, distances);
    drawGraph();

    QString result = "Кратчайшие расстояния:\nВершина\tРасстояние\n";
    for (size_t i = 0; i < distances.size(); ++i) {
        result += QString("%1\t%2\n")
        .arg(i)
            .arg(distances[i] == INT_MAX ? "∞" : QString::number(distances[i]));
    }
    ui->resultTextEdit->setPlainText(result);
}

void MainWindow::on_vertexCountButton_clicked()
{
    if (ui->vertexCountEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите количество вершин!");
        return;
    }

    bool ok;
    int newCount = ui->vertexCountEdit->text().toInt(&ok);
    if (!ok || newCount <= 0 || newCount > 100) {
        QMessageBox::warning(this, "Ошибка", "Некорректное количество вершин (1-100)!");
        return;
    }

    graph = Graph(newCount);
    currentSourceVertex = -1;
    shortestPathEdges.clear();
    updateGraphDisplay();
    drawGraph();
}

void MainWindow::on_clearButton_clicked()
{
    graph = Graph(graph.getVerticesCount());
    currentSourceVertex = -1;
    shortestPathEdges.clear();
    updateGraphDisplay();
    drawGraph();
    ui->resultTextEdit->clear();
}

void MainWindow::updateGraphDisplay()
{
    ui->statusbar->showMessage(
        QString("Граф содержит %1 вершин и %2 ребер")
            .arg(graph.getVerticesCount())
            .arg(graph.getEdges().size()));
}

void MainWindow::drawGraph()
{
    if (!ui || !ui->graphicsView) {
        qDebug() << "UI not initialized!";
        return;
    }

    QGraphicsScene *scene = ui->graphicsView->scene();
    if (!scene) {
        scene = new QGraphicsScene(this);
        ui->graphicsView->setScene(scene);
    }
    scene->clear();

    if (graph.getVerticesCount() <= 0) return;

    const int centerX = ui->graphicsView->width() / 2;
    const int centerY = ui->graphicsView->height() / 2;
    const int circleRadius = std::min(centerX, centerY) - VERTEX_RADIUS - 20;

    // Собираем позиции вершин
    QVector<QPointF> vertexPositions;
    for (int i = 0; i < graph.getVerticesCount(); ++i) {
        double angle = 2 * M_PI * i / graph.getVerticesCount();
        int x = centerX + circleRadius * std::cos(angle);
        int y = centerY + circleRadius * std::sin(angle);
        vertexPositions.append(QPointF(x, y));
    }

    // Стили для элементов
    QPen vertexPen(Qt::black, 2);
    QFont vertexFont("Arial", 10, QFont::Bold);
    QFont weightFont("Arial", 8, QFont::Bold);

    // Рисуем ребра
    const auto& edges = graph.getEdges();
    for (const auto& edge : edges) {
        int u = edge.first.first;
        int v = edge.first.second;
        int weight = edge.second;

        if (u >= vertexPositions.size() || v >= vertexPositions.size() || u < 0 || v < 0)
            continue;

        QPointF start = vertexPositions[u];
        QPointF end = vertexPositions[v];
        QLineF line(start, end);
        shortenLine(line, VERTEX_RADIUS);

        // Определяем стиль ребра
        bool isShortestPath = false;
        if (currentSourceVertex >= 0) {
            auto it = std::find(shortestPathEdges.begin(), shortestPathEdges.end(), edge);
            isShortestPath = (it != shortestPathEdges.end());
        }

        QColor edgeColor = isShortestPath ? SHORTEST_PATH_COLOR :
                               (weight < 0 ? NEGATIVE_EDGE_COLOR : EDGE_COLOR);
        int edgeWidth = isShortestPath ? 3 : 2;

        // Рисуем ребро
        scene->addLine(line, QPen(edgeColor, edgeWidth));
        drawArrow(scene, line.p2(), line.angle(), edgeColor);
        addWeightLabel(scene, line, weight);
    }

    // Рисуем вершины
    for (int i = 0; i < vertexPositions.size(); ++i) {
        QPointF pos = vertexPositions[i];
        QBrush vertexBrush = (i == currentSourceVertex) ?
                                 QBrush(SOURCE_VERTEX_COLOR) : QBrush(VERTEX_COLOR);

        scene->addEllipse(
            pos.x() - VERTEX_RADIUS, pos.y() - VERTEX_RADIUS,
            VERTEX_RADIUS*2, VERTEX_RADIUS*2,
            vertexPen, vertexBrush);

        QGraphicsTextItem *label = scene->addText(QString::number(i), vertexFont);
        label->setDefaultTextColor(Qt::white);
        label->setPos(pos.x() - label->boundingRect().width()/2,
                      pos.y() - label->boundingRect().height()/2);
    }
}

void MainWindow::shortenLine(QLineF& line, float radius) const
{
    if (line.length() <= 2 * radius) return;

    double angle = line.angle() * M_PI / 180.0;
    QPointF offset(radius * std::cos(angle), radius * std::sin(angle));
    line.setP1(line.p1() + offset);
    line.setP2(line.p2() - offset);
}

void MainWindow::drawArrow(QGraphicsScene* scene, const QPointF& endPoint, double angle, const QColor& color) const
{
    const double arrowSize = 10;
    double arrowAngle = angle * M_PI / 180.0;

    QPointF arrowP1 = endPoint + QPointF(
                          std::sin(arrowAngle + M_PI/3) * arrowSize,
                          std::cos(arrowAngle + M_PI/3) * arrowSize);

    QPointF arrowP2 = endPoint + QPointF(
                          std::sin(arrowAngle + M_PI - M_PI/3) * arrowSize,
                          std::cos(arrowAngle + M_PI - M_PI/3) * arrowSize);

    QPolygonF arrowHead;
    arrowHead << endPoint << arrowP1 << arrowP2;

    scene->addPolygon(arrowHead, QPen(color, 1), QBrush(color));
}

void MainWindow::addWeightLabel(QGraphicsScene* scene, const QLineF& line, int weight) const
{
    QFont weightFont("Arial", 8, QFont::Bold);
    QGraphicsTextItem *weightText = scene->addText(QString::number(weight), weightFont);

    QPointF midPoint = (line.p1() + line.p2()) / 2;
    QPointF normalVector(-line.dy(), line.dx());
    double length = std::sqrt(normalVector.x()*normalVector.x() + normalVector.y()*normalVector.y());
    if (length > 0) {
        normalVector /= length;
    }

    QPointF textPos = midPoint + normalVector * 10;
    weightText->setPos(textPos.x() - weightText->boundingRect().width()/2,
                       textPos.y() - weightText->boundingRect().height()/2);

    weightText->setDefaultTextColor(Qt::white);
    QGraphicsRectItem *textBg = scene->addRect(weightText->boundingRect().translated(weightText->pos()),
                                               QPen(Qt::NoPen), QBrush(QColor(0, 0, 0, 150)));
    textBg->setZValue(-1);
}

std::vector<std::pair<std::pair<int, int>, int>> MainWindow::findShortestPathEdges(
    const Graph& graph, int, const std::vector<int>& distances)
{
    std::vector<std::pair<std::pair<int, int>, int>> result;
    const auto& edges = graph.getEdges();

    for (const auto& edge : edges) {
        int u = edge.first.first;
        int v = edge.first.second;
        int weight = edge.second;

        if (u >= 0 && static_cast<size_t>(u) < distances.size() &&
            v >= 0 && static_cast<size_t>(v) < distances.size() &&
            distances[u] != INT_MAX &&
            distances[v] == distances[u] + weight) {
            result.push_back(edge);
        }
    }
    return result;
}
