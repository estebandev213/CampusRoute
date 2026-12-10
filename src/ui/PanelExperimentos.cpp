#include "ui/PanelExperimentos.h"

#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QHeaderView>
#include <QLabel>
#include <QLocale>
#include <QPushButton>
#include <QSet>
#include <QTableWidget>
#include <QTextStream>
#include <QVBoxLayout>

#include <array>
#include <cmath>

namespace {

constexpr auto encabezado = "algoritmo,vertices,aristas,repeticiones,minimo_us,maximo_us,"
                            "promedio_us,mediana_us,desviacion_us,distancia_m,conexiones,"
                            "visitados,adyacencias";
constexpr std::array columnas{0, 1, 2, 3, 7, 9, 10, 11, 12};

} // namespace

PanelExperimentos::PanelExperimentos(QWidget* padre)
    : QWidget(padre)
{
    auto* contenido = new QVBoxLayout(this);
    contenido->setContentsMargins(16, 16, 16, 16);
    contenido->setSpacing(12);

    auto* ayuda = new QLabel("Abre el archivo benchmark_summary.csv generado por "
                             "campusroute_benchmark para comparar los tamaños de entrada.");
    ayuda->setWordWrap(true);
    contenido->addWidget(ayuda);

    auto* abrir = new QPushButton("Abrir resumen CSV");
    abrir->setObjectName("primary");
    contenido->addWidget(abrir, 0, Qt::AlignLeft);
    connect(abrir, &QPushButton::clicked, this, &PanelExperimentos::abrirResumen);

    estado_ = new QLabel("Selecciona un archivo para ver las mediciones.");
    estado_->setTextFormat(Qt::PlainText);
    estado_->setWordWrap(true);
    estado_->setObjectName("warning");
    contenido->addWidget(estado_);

    tabla_ = new QTableWidget(0, static_cast<int>(columnas.size()));
    tabla_->setHorizontalHeaderLabels({"Algoritmo", "Vértices", "Aristas", "Repeticiones",
                                      "Mediana (µs)", "Distancia (m)", "Conexiones",
                                      "Visitados", "Adyacencias"});
    tabla_->verticalHeader()->hide();
    tabla_->verticalHeader()->setDefaultSectionSize(31);
    tabla_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabla_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabla_->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabla_->setAlternatingRowColors(true);
    contenido->addWidget(tabla_, 1);
}

void PanelExperimentos::abrirResumen()
{
    const auto ruta = QFileDialog::getOpenFileName(this, "Abrir resultados del benchmark",
        QDir::current().filePath("results/benchmark_summary.csv"), "Archivos CSV (*.csv)");
    if (ruta.isEmpty()) {
        return;
    }
    tabla_->setRowCount(0);
    QFile archivo(ruta);
    if (!archivo.open(QIODevice::ReadOnly | QIODevice::Text) || archivo.size() > 16384) {
        estado_->setText("No se pudo leer el archivo como resumen del benchmark.");
        return;
    }

    QTextStream entrada(&archivo);
    if (entrada.readLine() != QString::fromLatin1(encabezado)) {
        estado_->setText("El encabezado no corresponde al resumen del benchmark.");
        return;
    }
    QList<QStringList> filas;
    QSet<QString> combinaciones;
    while (!entrada.atEnd()) {
        const auto celdas = entrada.readLine().split(',');
        if (celdas.size() != 13 || filas.size() >= 9
            || (celdas[0] != "BFS" && celdas[0] != "DFS" && celdas[0] != "Dijkstra")) {
            estado_->setText("El resumen contiene una fila inválida.");
            return;
        }
        for (int columna = 1; columna < celdas.size(); ++columna) {
            bool valido = false;
            const double valor = celdas[columna].toDouble(&valido);
            const bool esEntero = columna < 4 || columna > 8;
            if (!valido || !std::isfinite(valor) || valor < 0
                || (esEntero && std::floor(valor) != valor)) {
                estado_->setText("El resumen contiene una métrica inválida.");
                return;
            }
        }
        const auto clave = celdas[0] + ":" + QString::number(celdas[1].toDouble());
        if (combinaciones.contains(clave)) {
            estado_->setText("El archivo repite una combinación de algoritmo y tamaño.");
            return;
        }
        combinaciones.insert(clave);
        filas.append(celdas);
    }
    if (entrada.status() != QTextStream::Ok || (filas.size() != 3 && filas.size() != 9)) {
        estado_->setText("El resumen debe contener las 3 filas de la prueba rápida o las 9 del experimento.");
        return;
    }

    const QLocale formato(QLocale::Spanish);
    tabla_->setRowCount(static_cast<int>(filas.size()));
    for (int fila = 0; fila < filas.size(); ++fila) {
        const auto& celdas = filas[fila];
        for (int indice = 0; indice < static_cast<int>(columnas.size()); ++indice) {
            const int columna = columnas[indice];
            const auto valor = columna == 7 ? formato.toString(celdas[columna].toDouble(), 'f', 3)
                                            : celdas[columna];
            auto* celda = new QTableWidgetItem(valor);
            if (columna != 0) {
                celda->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            }
            tabla_->setItem(fila, indice, celda);
        }
    }
    estado_->setText(filas.size() == 9 ? "Experimento completo · tres tamaños de cuadrícula"
                                       : "Prueba rápida · cuadrícula de 10 × 10");
}
