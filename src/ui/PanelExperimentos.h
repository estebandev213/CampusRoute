#pragma once

#include <QWidget>

class QLabel;
class QTableWidget;
class BenchmarkChart;

class PanelExperimentos : public QWidget
{
public:
    explicit PanelExperimentos(QWidget* padre = nullptr);

private:
    void abrirResumen();

    QLabel* estado_;
    QTableWidget* tabla_;
    BenchmarkChart* chart_;
};
