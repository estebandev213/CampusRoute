#pragma once

#include <QFrame>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QSvgRenderer>

namespace ui {

inline QIcon icon(const QString& name)
{
    if (name.isEmpty())
        return {};
    QSvgRenderer svg(QString(":/icons/%1.svg").arg(name));
    QPixmap image(96, 96);
    image.fill(Qt::transparent);
    QPainter painter(&image);
    svg.render(&painter);
    painter.end();
    return QIcon(image);
}

inline QLabel* label(const QString& value, const char* role = nullptr)
{
    auto* widget = new QLabel(value);
    if (role)
        widget->setObjectName(role);
    return widget;
}

inline QLabel* iconLabel(const QString& name, int size)
{
    auto* widget = new QLabel;
    widget->setFixedSize(size, size);
    widget->setPixmap(icon(name).pixmap({size, size}, widget->devicePixelRatioF()));
    return widget;
}

inline QHBoxLayout* heading(const QString& title, const QString& symbol,
                            const char* role = "heading", int size = 22)
{
    auto* row = new QHBoxLayout;
    row->setSpacing(10);
    row->addWidget(iconLabel(symbol, size));
    row->addWidget(label(title, role));
    return row;
}

inline QFrame* panel()
{
    auto* frame = new QFrame;
    frame->setObjectName("panel");
    return frame;
}

inline QPushButton* button(const QString& value, const QString& symbol,
                           const char* role = nullptr, int size = 16)
{
    auto* widget = new QPushButton(icon(symbol), value);
    widget->setIconSize({size, size});
    widget->setCursor(Qt::PointingHandCursor);
    if (role)
        widget->setObjectName(role);
    return widget;
}

} // namespace ui
