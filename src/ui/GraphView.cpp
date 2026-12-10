#include "ui/GraphView.h"

#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QMouseEvent>
#include <QResizeEvent>
#include <QPainter>
#include <QFont>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QVariant>
#include <QString>
#include <array>
#include <algorithm>

namespace {
const std::array<QPointF,12> positions{{
    {85,220},{240,75},{240,300},{440,300},{440,75},{650,75},
    {240,455},{440,455},{650,455},{825,270},{825,75},{85,75}
}};
bool contains(const std::vector<int>& ids, int id)
{
    return std::find(ids.begin(),ids.end(),id)!=ids.end();
}
bool onRoute(const std::vector<int>& path, int a, int b)
{
    for (std::size_t i=1;i<path.size();++i)
        if ((path[i-1]==a && path[i]==b)||(path[i-1]==b && path[i]==a)) return true;
    return false;
}
QGraphicsSimpleTextItem* centered(QGraphicsScene* scene, const QString& text,
                                QPointF point, const QColor& color, QFont font)
{
    auto* item=scene->addSimpleText(text,font);
    item->setBrush(color);
    item->setPos(point-QPointF(item->boundingRect().width()/2,item->boundingRect().height()/2));
    return item;
}
}

GraphView::GraphView(const campusroute::Graph& graph, QWidget* parent)
    : QGraphicsView(parent), graph_(graph), canvas_(new QGraphicsScene(this))
{
    setScene(canvas_);
    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::TextAntialiasing);
    setFrameShape(QFrame::NoFrame);
    setBackgroundBrush(QColor("#111c2e"));
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setMinimumSize(430,250);
    canvas_->setSceneRect(0,0,910,520);
    showState(0,4,{},{});
}

void GraphView::showState(int origin,int destination,const std::vector<int>& visited,
                          const std::vector<int>& path)
{
    canvas_->clear();
    const QColor grid("#1c2b40");
    for (int x=10;x<910;x+=25) canvas_->addLine(x,0,x,520,QPen(grid,0));
    for (int y=10;y<520;y+=25) canvas_->addLine(0,y,910,y,QPen(grid,0));
    QFont weightFont("Segoe UI",12);
    for (int a=0;a<static_cast<int>(graph_.size());++a) {
        for (const auto& e:graph_.neighbors(a)) {
            if (e.to<=a) continue;
            const auto p=positions.at(a),q=positions.at(e.to);
            const bool active=onRoute(path,a,e.to);
            QPen pen(QColor(active?"#10b981":"#536783"),active?5.0:2.0);
            pen.setCapStyle(Qt::RoundCap);
            canvas_->addLine(QLineF(p,q),pen);
            const auto middle=(p+q)/2;
            auto* bg=canvas_->addRect(QRectF(middle-QPointF(26,12),QSizeF(52,24)),
                                      QPen(Qt::NoPen),QBrush(QColor("#111c2e")));
            bg->setZValue(1);
            auto* label=centered(canvas_,QString::number(e.weight)+" m",middle,
                                 QColor(active?"#a7f3d0":"#cbd5e1"),weightFont);
            label->setZValue(2);
        }
    }
    for (int v=0;v<static_cast<int>(graph_.size());++v) {
        const auto p=positions.at(v);
        const bool route=contains(path,v), seen=contains(visited,v);
        const QColor fill(route?"#155c48":seen?"#124e70":"#263952");
        QColor border(route?"#6ee7b7":seen?"#38bdf8":"#8294ae");
        if (v==origin || v==destination) {
            const QColor ring(v==destination?"#f59e0b":"#38bdf8");
            canvas_->addEllipse(QRectF(p-QPointF(29,29),QSizeF(58,58)),QPen(ring,2.5),QBrush(Qt::NoBrush))->setZValue(3);
        }
        auto* node=canvas_->addEllipse(QRectF(p-QPointF(23,23),QSizeF(46,46)),QPen(border,2),QBrush(fill));
        node->setZValue(4); node->setData(0,v);
        node->setToolTip(QString::fromStdString(graph_.name(v)));
        auto* id=centered(canvas_,QString(QChar(static_cast<char>('A'+v))),p,QColor("#f1f5f9"),
                          QFont("Segoe UI",15,QFont::Bold));
        id->setZValue(5); id->setData(0,v);
        auto* name=centered(canvas_,QString::fromStdString(graph_.name(v)),p+QPointF(0,43),
                            QColor("#cbd5e1"),QFont("Segoe UI",11));
        name->setZValue(5); name->setData(0,v);
    }
    fitInView(canvas_->sceneRect(),Qt::KeepAspectRatio);
}

void GraphView::resizeEvent(QResizeEvent* event)
{
    QGraphicsView::resizeEvent(event);
    fitInView(canvas_->sceneRect(),Qt::KeepAspectRatio);
}
void GraphView::mousePressEvent(QMouseEvent* event)
{
    auto* item=itemAt(event->position().toPoint());
    if (item && item->data(0).isValid() && onVertexSelected && event->button()==Qt::LeftButton) {
        onVertexSelected(item->data(0).toInt(),event->modifiers().testFlag(Qt::ShiftModifier));
        event->accept(); return;
    }
    QGraphicsView::mousePressEvent(event);
}
