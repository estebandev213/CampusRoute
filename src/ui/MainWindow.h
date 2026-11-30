#pragma once

#include <QMainWindow>
#include <array>
#include "core/Graph.h"
#include "core/RouteResult.h"

class GraphView;
class QComboBox;
class QLabel;
class QPushButton;
class QTableWidget;
class QTimer;
class QSlider;

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget* parent=nullptr);
private:
    campusroute::Graph graph_;
    GraphView* map_;
    QComboBox *origin_, *destination_, *algorithm_;
    QLabel *status_, *route_, *distance_, *connections_, *visited_, *examined_, *time_, *order_;
    QPushButton *replay_, *pause_;
    QTableWidget* comparison_;
    QTimer* timer_;
    QSlider* speed_;
    std::array<campusroute::RouteResult,3> results_;
    bool hasResults_=false;
    std::size_t step_=0;

    void execute();
    void reset();
    void showResult();
    void startReplay();
    void advanceReplay();
    void stopReplay();
    void updateComparison();
};
