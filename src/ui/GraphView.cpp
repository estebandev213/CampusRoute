#include "ui/GraphView.h"

#include <QGraphicsScene>
#include <QHelpEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QToolTip>

#include <algorithm>
#include <array>
#include <cmath>

namespace {
const std::array<QPointF, 12> diagram{{
    {.12,.43}, {.29,.15}, {.29,.59}, {.48,.59}, {.48,.15}, {.66,.15},
    {.29,.86}, {.48,.86}, {.68,.86}, {.86,.54}, {.86,.15}, {.11,.15}
}};
// Landmarks and path bends are measured on the normalized image plane.
const std::array<QPointF, 12> campusAnchors{{
    {.132,.443}, {.272,.265}, {.274,.611}, {.469,.508}, {.466,.286}, {.645,.274},
    {.271,.794}, {.478,.794}, {.686,.795}, {.830,.521}, {.834,.284}, {.096,.172}
}};
const QColor ink("#08111e");
const QColor mint("#00ebbe");
const QColor sky("#38bdf8");
const QColor amber("#ffca43");
const QColor labelInk("#f1f5fb");

QFont mapFont(qreal pixels, bool bold = false)
{
    QFont font("Segoe UI");
    font.setPixelSize(qRound(pixels));
    font.setBold(bold);
    return font;
}

QRectF centeredRect(const QPointF& center, qreal width, qreal height)
{
    return {center.x() - width / 2, center.y() - height / 2, width, height};
}

bool onRoute(const std::vector<int>& path, int a, int b)
{
    return std::adjacent_find(path.begin(), path.end(), [=](int from, int to) {
        return (from == a && to == b) || (from == b && to == a);
    }) != path.end();
}

void outline(QPainter& painter, const QColor& color, qreal width)
{
    painter.setPen(QPen(color, width, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(Qt::NoBrush);
}
}

GraphView::GraphView(const campusroute::Graph& graph, QWidget* parent)
    : QGraphicsView(parent), graph_(graph), campus_(":/images/campus-map.png")
{
    setObjectName("campusMap");
    setAccessibleName("Mapa del campus");
    setToolTip("Clic para elegir destino · Mayús + clic para elegir origen");
    setScene(new QGraphicsScene(this));
    setAlignment(Qt::AlignLeft | Qt::AlignTop);
    setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing | QPainter::SmoothPixmapTransform);
    setFrameShape(QFrame::NoFrame);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setMinimumHeight(220);
    setMouseTracking(true);
}

void GraphView::setMode(Mode mode)
{
    mode_ = mode;
    viewport()->update();
}

void GraphView::showState(int origin, int destination, const std::vector<int>& visited,
                          const std::vector<int>& path)
{
    origin_ = origin;
    destination_ = destination;
    visited_ = visited;
    path_ = path;
    viewport()->update();
}

QRectF GraphView::drawingArea() const
{
    const QRectF bounds = sceneRect();
    if (mode_ == Mode::Campus && !campus_.isNull()) {
        QSizeF fitted = campus_.size();
        fitted.scale(bounds.size(), Qt::KeepAspectRatio);
        return centeredRect(bounds.center(), fitted.width(), fitted.height());
    }
    const qreal height = std::min(bounds.height() - 20, bounds.width() / 2.5);
    const qreal width = std::min(bounds.width() - 22, height * 3.5);
    return centeredRect(bounds.center() - QPointF(0, 9), width, height);
}

QPointF GraphView::position(int vertex, const QRectF& area) const
{
    const QPointF anchor = (mode_ == Mode::Campus ? campusAnchors : diagram).at(vertex);
    return area.topLeft() + QPointF(anchor.x() * area.width(), anchor.y() * area.height());
}

qreal GraphView::markerScale() const
{
    const QRectF area = drawingArea();
    return std::clamp(std::min(area.width() / 835, area.height() / 285), .82, 1.42);
}

QString GraphView::label(int vertex) const
{
    QString name = QString::fromStdString(graph_.name(vertex));
    if (mode_ == Mode::Nodes && (vertex == 0 || vertex == 2 || vertex == 8 || vertex == 11))
        name.replace(' ', '\n');
    return name;
}

void GraphView::drawBackground(QPainter* painter, const QRectF& exposed)
{
    const QRectF bounds = sceneRect();
    const QRectF area = drawingArea();
    painter->fillRect(exposed, QColor("#111e30"));
    QPainterPath clip;
    clip.addRoundedRect(bounds, 10, 10);
    painter->setClipPath(clip, Qt::IntersectClip);
    painter->fillRect(exposed, ink);

    if (mode_ == Mode::Campus && !campus_.isNull()) {
        painter->drawPixmap(area, campus_, campus_.rect());
        painter->fillRect(area, QColor(6, 18, 29, 60));
    } else {
        painter->setPen(QPen(QColor("#1b2c42"), 1.5, Qt::SolidLine, Qt::RoundCap));
        QPolygonF dots;
        for (int y = 12; y < bounds.height(); y += 14)
            for (int x = 12; x < bounds.width(); x += 14)
                dots << QPointF(x, y);
        painter->drawPoints(dots);
    }

    drawEdges(*painter, area);
    drawNodes(*painter, area);
}

void GraphView::drawEdges(QPainter& painter, const QRectF& area) const
{
    const bool campus = mode_ == Mode::Campus;
    const qreal scale = markerScale();
    struct Edge {
        QPolygonF points;
        QPointF weightAnchor;
        int weight;
        bool active;
    };
    std::vector<Edge> edges;
    for (int a = 0; a < static_cast<int>(graph_.size()); ++a) {
        for (const auto& edge : graph_.neighbors(a)) {
            const int b = edge.to;
            if (b <= a)
                continue;
            const auto from = position(a, area);
            const auto to = position(b, area);
            Edge visual{{from}, {}, edge.weight, onRoute(path_, a, b)};
            if (campus) {
                const auto bend = [&](qreal x, qreal y) {
                    visual.points << area.topLeft() + QPointF(x * area.width(), y * area.height());
                };
                if (a == 0 && b == 2) {
                    bend(.208,.502);
                    bend(.227,.570);
                } else if (a == 1 && b == 4) {
                    bend(.335,.234);
                    bend(.405,.234);
                } else if (a == 2 && b == 3) {
                    bend(.322,.515);
                } else if (a == 4 && b == 5) {
                    bend(.529,.234);
                    bend(.577,.234);
                } else if (a == 5 && b == 9) {
                    bend(.682,.319);
                    bend(.778,.507);
                } else if (a == 8 && b == 9) {
                    bend(.748,.771);
                    bend(.812,.601);
                }
            }
            visual.points << to;
            const int middle = visual.points.size() / 2;
            const auto p = visual.points[middle - 1];
            const auto q = visual.points[middle];
            const auto delta = q - p;
            QPointF offset = std::abs(delta.x()) < 20 * scale
                ? QPointF(delta.y() >= 0 ? -23 : 23, 0) : QPointF(0, -11);
            if (campus && a == 0 && b == 2)
                offset = QPointF(10, -7);
            if (campus && a == 2 && b == 6)
                offset = QPointF(27, 4);
            if (!campus && a == 2 && b == 6)
                offset = QPointF(-31, 6);
            visual.weightAnchor = (p + q) / 2 + offset * scale;
            edges.push_back(std::move(visual));
        }
    }

    for (const auto& edge : edges) {
        if (edge.active)
            continue;
        if (campus) {
            outline(painter, QColor(7, 16, 24, 165), 4 * scale);
            painter.drawPolyline(edge.points);
        }
        outline(painter, campus ? QColor("#c4d6d6") : QColor("#59769a"), 1.35 * scale);
        painter.drawPolyline(edge.points);
    }
    for (const auto& edge : edges) {
        if (!edge.active)
            continue;
        outline(painter, QColor(0, 235, 190, 28), 13 * scale);
        painter.drawPolyline(edge.points);
        outline(painter, QColor(0, 235, 190, 65), 8 * scale);
        painter.drawPolyline(edge.points);
        outline(painter, mint, 3.7 * scale);
        painter.drawPolyline(edge.points);
    }
    painter.setFont(mapFont(11.4 * scale, true));
    for (const auto& edge : edges) {
        const QString weight = QString::number(edge.weight) + " m";
        const QRectF tag = centeredRect(edge.weightAnchor,
            painter.fontMetrics().horizontalAdvance(weight) + 8 * scale, 15 * scale);
        painter.setPen(Qt::NoPen);
        painter.setBrush(campus ? QColor(7, 16, 26, 216) : ink);
        painter.drawRoundedRect(tag, 4, 4);
        painter.setPen(edge.active ? QColor("#d4fff5") : QColor("#e6edf9"));
        painter.drawText(tag, Qt::AlignCenter, weight);
    }
}

void GraphView::drawNodes(QPainter& painter, const QRectF& area) const
{
    const qreal scale = markerScale();
    const bool campus = mode_ == Mode::Campus;
    for (int vertex = 0; vertex < static_cast<int>(graph_.size()); ++vertex) {
        const QPointF anchor = position(vertex, area);
        const bool active = std::find(path_.begin(), path_.end(), vertex) != path_.end();
        const bool seen = std::find(visited_.begin(), visited_.end(), vertex) != visited_.end();
        const bool origin = vertex == origin_;
        const bool destination = vertex == destination_;
        const bool isolated = graph_.neighbors(vertex).empty();
        QColor border = isolated ? QColor("#7285a1") : QColor("#5188ba");
        QColor fill = isolated ? QColor("#1a2536") : QColor("#192c43");
        if (seen) {
            border = sky;
            fill = QColor("#13344c");
        }
        if (active || origin) {
            border = mint;
            fill = QColor("#0d3c3d");
        }
        if (destination) {
            border = amber;
            fill = QColor("#422d18");
        }

        const qreal radius = (campus ? 13 : 15) * scale;
        if (active || destination || origin) {
            QRadialGradient glow(anchor, radius + 11 * scale);
            QColor bloom = border;
            bloom.setAlpha(124);
            glow.setColorAt(.55, bloom);
            bloom.setAlpha(48);
            glow.setColorAt(.74, bloom);
            bloom.setAlpha(0);
            glow.setColorAt(1, bloom);
            painter.setPen(Qt::NoPen);
            painter.setBrush(glow);
            painter.drawEllipse(anchor, glow.radius(), glow.radius());
        }
        painter.setPen(QPen(border, (active || origin || destination ? 2 : 1.4) * scale,
                            isolated ? Qt::DashLine : Qt::SolidLine));
        painter.setBrush(fill);
        painter.drawEllipse(anchor, radius, radius);

        painter.setPen(destination ? QColor("#ffe69a") : labelInk);
        painter.setFont(mapFont(14 * scale, true));
        painter.drawText(centeredRect(anchor, radius * 2, radius * 2), Qt::AlignCenter,
                         QString(QChar('A' + vertex)));

        painter.setFont(mapFont(11 * scale, campus));
        const QFontMetrics bounds(painter.font());
        const auto lines = label(vertex).split('\n');
        qreal y = anchor.y() + radius + 3 * scale;
        for (const auto& line : lines) {
            const qreal w = bounds.horizontalAdvance(line) + 8 * scale;
            const QRectF tag(anchor.x() - w / 2, y, w, bounds.height() + 1);
            painter.setPen(Qt::NoPen);
            painter.setBrush(campus ? QColor(7, 16, 26, 232) : ink);
            painter.drawRoundedRect(tag, 4, 4);
            painter.setPen(isolated ? QColor("#bdcadd") : labelInk);
            painter.drawText(tag, Qt::AlignCenter, line);
            y += bounds.height() - 1;
        }
    }
}

void GraphView::resizeEvent(QResizeEvent* event)
{
    QGraphicsView::resizeEvent(event);
    setSceneRect(QRectF(QPointF(), viewport()->size()));
}

int GraphView::vertexAt(const QPointF& point) const
{
    const QRectF area = drawingArea();
    const qreal scale = markerScale();
    const QFontMetrics metrics(mapFont(11 * scale, mode_ == Mode::Campus));
    for (int vertex = 0; vertex < static_cast<int>(graph_.size()); ++vertex) {
        const QPointF anchor = position(vertex, area);
        const qreal radius = 17 * scale;
        if (QLineF(point, anchor).length() <= radius)
            return vertex;
        qreal y = anchor.y() + radius;
        for (const auto& line : label(vertex).split('\n')) {
            const qreal w = metrics.horizontalAdvance(line) + 8 * scale;
            if (QRectF(anchor.x() - w / 2, y, w, metrics.height()).contains(point))
                return vertex;
            y += metrics.height() - 1;
        }
    }
    return -1;
}

void GraphView::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && onVertexSelected) {
        const int vertex = vertexAt(mapToScene(event->position().toPoint()));
        if (vertex >= 0) {
            onVertexSelected(vertex, event->modifiers().testFlag(Qt::ShiftModifier));
            event->accept();
            return;
        }
    }
    QGraphicsView::mousePressEvent(event);
}

void GraphView::mouseMoveEvent(QMouseEvent* event)
{
    const bool overNode = vertexAt(mapToScene(event->position().toPoint())) >= 0;
    viewport()->setCursor(overNode ? Qt::PointingHandCursor : Qt::ArrowCursor);
    QGraphicsView::mouseMoveEvent(event);
}

bool GraphView::viewportEvent(QEvent* event)
{
    if (event->type() == QEvent::ToolTip) {
        const auto* help = static_cast<QHelpEvent*>(event);
        const int vertex = vertexAt(mapToScene(help->pos()));
        const QString name = vertex < 0 ? QString() : QString::fromStdString(graph_.name(vertex)) + "\n";
        QToolTip::showText(help->globalPos(), name + toolTip(), viewport());
        return true;
    }
    return QGraphicsView::viewportEvent(event);
}
