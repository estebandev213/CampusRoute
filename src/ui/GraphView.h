#pragma once

#include "core/Graph.h"
#include <QGraphicsView>
#include <functional>
#include <vector>

class GraphView : public QGraphicsView
{
public:
    explicit GraphView(const campusroute::Graph& graph, QWidget* parent = nullptr);
    void showState(int origin, int destination, const std::vector<int>& visited,
                   const std::vector<int>& path);
    std::function<void(int, bool)> onVertexSelected;
protected:
    void resizeEvent(QResizeEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
private:
    const campusroute::Graph& graph_;
    QGraphicsScene* canvas_;
};
