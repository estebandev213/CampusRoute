#pragma once

#include <QWidget>

class BenchmarkChart;
class QComboBox;
class QLabel;
class QStackedWidget;
class QTableWidget;

class PanelExperimentos : public QWidget
{
public:
    explicit PanelExperimentos(QWidget* parent = nullptr);

private:
    void abrirResumen();
    void cargarResumen(const QString& ruta);

    QLabel* estado_;
    QComboBox* tamanos_;
    QStackedWidget* contenido_;
    QTableWidget* tabla_;
    BenchmarkChart* tiempos_;
    BenchmarkChart* crecimiento_;
};
