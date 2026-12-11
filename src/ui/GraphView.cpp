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
#include <QPainterPath>
#include <QLineF>
#include <QVariant>
#include <QString>
#include <array>
#include <algorithm>

namespace {
const std::array<QPointF,12> positions{{
    {115,187},{310,65},{310,240},{555,240},{555,65},{800,65},
    {310,410},{555,410},{800,410},{1030,240},{1030,65},{115,65}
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
    setBackgroundBrush(QColor("#0b1524"));
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setMinimumSize(430,250);
    canvas_->setSceneRect(0,0,1145,480);
    showState(0,4,{},{});
}

void GraphView::showState(int origin,int destination,const std::vector<int>& visited,
                          const std::vector<int>& path)
{
    canvas_->clear();
    const QColor grid("#18283b");
    for (int x=15;x<1145;x+=25)
        for (int y=15;y<480;y+=25)
            canvas_->addEllipse(x,y,1.5,1.5,QPen(Qt::NoPen),QBrush(grid));
    QFont weightFont("Segoe UI",13,QFont::DemiBold);
    for (int a=0;a<static_cast<int>(graph_.size());++a) {
        for (const auto& e:graph_.neighbors(a)) {
            if (e.to<=a) continue;
            const auto p=positions.at(a),q=positions.at(e.to);
            const bool active=onRoute(path,a,e.to);
            if (active) {
                QPen halo(QColor("#1b5556"),11.0); halo.setCapStyle(Qt::RoundCap);
                canvas_->addLine(QLineF(p,q),halo);
            }
            QPen pen(QColor(active?"#5eead4":"#536983"),active?4.5:2.4);
            pen.setCapStyle(Qt::RoundCap);
            canvas_->addLine(QLineF(p,q),pen);
            auto middle=(p+q)/2;
            if (p.x()==q.x()) middle+=QPointF(40,8);
            else if (p.y()!=q.y()) middle+=QPointF(14,-13);
            QPainterPath capsule;
            capsule.addRoundedRect(QRectF(middle-QPointF(35,15),QSizeF(70,30)),7,7);
            auto* bg=canvas_->addPath(capsule,QPen(QColor(active?"#28534c":"#26364a"),1),QBrush(QColor("#0f1d2e")));
            bg->setZValue(1);
            auto* label=centered(canvas_,QString::number(e.weight)+" m",middle,
                                 QColor(active?"#99f6e4":"#b9c9dd"),weightFont);
            label->setZValue(2);
        }
    }
    for (int v=0;v<static_cast<int>(graph_.size());++v) {
        const auto p=positions.at(v);
        const bool route=contains(path,v), seen=contains(visited,v);
        const bool isolated=graph_.neighbors(v).empty();
        const QColor fill(route?"#194c46":seen?"#193e65":"#19283b");
        QColor border(route?"#5eead4":seen?"#60a5fa":"#6b829e");
        if (isolated && v!=origin && v!=destination) border=QColor("#78899f");
        if (v==origin || v==destination) {
            const QColor ring(v==destination?"#fbbf24":"#60a5fa");
            canvas_->addEllipse(QRectF(p-QPointF(34,34),QSizeF(68,68)),QPen(ring,2.5),QBrush(Qt::NoBrush))->setZValue(3);
        }
        auto* node=canvas_->addEllipse(QRectF(p-QPointF(27,27),QSizeF(54,54)),QPen(border,2.5,isolated?Qt::DashLine:Qt::SolidLine),QBrush(fill));
        node->setZValue(4); node->setData(0,v);
        node->setToolTip(QString::fromStdString(graph_.name(v)));
        auto* id=centered(canvas_,QString(QChar(static_cast<char>('A'+v))),p,QColor("#f1f5f9"),
                          QFont("Segoe UI",18,QFont::Bold));
        id->setZValue(5); id->setData(0,v);
        auto* name=centered(canvas_,QString::fromStdString(graph_.name(v)),p+QPointF(0,44),
                            QColor(route?"#99f6e4":"#dbe7f5"),QFont("Segoe UI",13,QFont::DemiBold));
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
