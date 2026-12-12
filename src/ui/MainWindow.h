#pragma once

#include "core/Graph.h"
#include "core/RouteResult.h"

#include <QMainWindow>
#include <array>

class GraphView;
class QComboBox;
class QFrame;
class QLabel;
class QPushButton;
class QTableWidget;
class QTimer;
class QSlider;

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    QWidget* makeCampusPage();
    QFrame* makeControls();
    QFrame* makeMapPanel();
    QFrame* makeComparison();

    void execute();
    void reset();
    void showResult();
    void startReplay();
    void advanceReplay();
    void stopReplay();
    void updateComparison();
    int replayInterval() const;

    campusroute::Graph graph_;
    GraphView* map_;
    QComboBox *origin_, *destination_, *algorithm_;
    QLabel *status_, *speedValue_;
    std::array<QLabel*, 5> metrics_;
    QPushButton *replay_, *pause_;
    QTableWidget* comparison_;
    QTimer* timer_;
    QSlider* speed_;
    std::array<campusroute::RouteResult, 3> results_;
    bool hasResults_ = false;
    std::size_t step_ = 0;
};
