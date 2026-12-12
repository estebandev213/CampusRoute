#pragma once

#include "core/Graph.h"

#include <QGraphicsView>
#include <QPixmap>
#include <functional>
#include <vector>

class GraphView : public QGraphicsView
{
public:
    enum class Mode { Nodes, Campus };

    explicit GraphView(const campusroute::Graph& graph, QWidget* parent = nullptr);
    void setMode(Mode mode);
    void showState(int origin, int destination, const std::vector<int>& visited,
                   const std::vector<int>& path);
    std::function<void(int, bool)> onVertexSelected;

protected:
    void drawBackground(QPainter* painter, const QRectF& exposed) override;
    void resizeEvent(QResizeEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    bool viewportEvent(QEvent* event) override;

private:
    QRectF drawingArea() const;
    QPointF position(int vertex, const QRectF& area) const;
    qreal markerScale() const;
    QString label(int vertex) const;
    int vertexAt(const QPointF& point) const;
    void drawEdges(QPainter& painter, const QRectF& area) const;
    void drawNodes(QPainter& painter, const QRectF& area) const;

    const campusroute::Graph& graph_;
    const QPixmap campus_;
    Mode mode_ = Mode::Nodes;
    int origin_ = 0;
    int destination_ = 4;
    std::vector<int> visited_;
    std::vector<int> path_;
};
