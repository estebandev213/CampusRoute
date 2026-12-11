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
#include <QHBoxLayout>
#include <QFrame>
#include <QPainter>
#include <QMap>
#include <QFont>
#include <QColor>
#include <algorithm>

#include <array>
#include <cmath>

namespace {

constexpr auto encabezado = "algoritmo,vertices,aristas,repeticiones,minimo_us,maximo_us,"
                            "promedio_us,mediana_us,desviacion_us,distancia_m,conexiones,"
                            "visitados,adyacencias";
constexpr std::array columnas{0, 1, 2, 3, 7, 9, 10, 11, 12};

} // namespace

// Presentation only: the chart consumes the same validated rows as the table.
class BenchmarkChart final : public QWidget
{
public:
    explicit BenchmarkChart(QWidget* parent=nullptr) : QWidget(parent) {
        setMinimumHeight(210);
        setMaximumHeight(255);
        setAccessibleName("Comparación gráfica de medianas por tamaño");
    }
    void setRows(const QList<QStringList>& rows) {
        values_.clear();
        for (const auto& row : rows)
            values_[row[1].toDouble()][row[0]]=row[7].toDouble();
        update();
    }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setFont(QFont("Segoe UI",10));
        if (values_.isEmpty()) {
            p.setPen(QColor("#a6b5c9"));
            p.drawText(rect(),Qt::AlignCenter,"Importa el CSV para visualizar las mediciones.");
            return;
        }
        const QStringList algorithms{"BFS","DFS","Dijkstra"};
        const std::array<QColor,3> colors{QColor("#60a5fa"),QColor("#c4b5fd"),QColor("#5eead4")};
        const int n=static_cast<int>(values_.size());
        const qreal gap=10.0;
        const qreal w=(width()-gap*(n-1))/n;
        if(w<100) return;
        int group=0;
        const QLocale format(QLocale::Spanish);
        for(auto it=values_.cbegin();it!=values_.cend();++it,++group) {
            const qreal x=group*(w+gap);
            p.setPen(QPen(QColor("#26364a")));
            p.setBrush(QColor("#0e1828"));
            p.drawRoundedRect(QRectF(x+1,1,w-2,height()-2),9,9);
            p.setPen(QColor("#eef5ff"));
            p.setFont(QFont("Segoe UI",12,QFont::DemiBold));
            p.drawText(QRectF(x+12,10,w-24,24),Qt::AlignVCenter,
                       QString::number(it.key(),'g',12)+" vértices");
            p.setFont(QFont("Segoe UI",9));
            p.setPen(QColor("#a6b5c9"));
            p.drawText(QRectF(x+12,35,w-24,17),Qt::AlignVCenter,"Mediana (µs) · escala local");
            double maximum=0;
            for(double v:it.value()) maximum=std::max(maximum,v);
            for(int i=0;i<3;++i) {
                const qreal y=60+i*42;
                const bool present=it.value().contains(algorithms[i]);
                const double value=it.value().value(algorithms[i]);
                p.setPen(colors[i]);
                p.setFont(QFont("Segoe UI",10,QFont::DemiBold));
                p.drawText(QRectF(x+12,y,w-24,18),Qt::AlignLeft|Qt::AlignVCenter,algorithms[i]);
                p.setPen(QColor("#e8eef8"));
                p.drawText(QRectF(x+12,y,w-24,18),Qt::AlignRight|Qt::AlignVCenter,
                           present?format.toString(value,'f',3):QString("—"));
                const QRectF track(x+12,y+23,w-24,9);
                p.setPen(Qt::NoPen); p.setBrush(QColor("#26364a"));
                p.drawRoundedRect(track,4,4);
                if(present && maximum>0 && value>0) {
                    p.setBrush(colors[i]);
                    p.drawRoundedRect(QRectF(track.x(),track.y(),track.width()*value/maximum,track.height()),4,4);
                }
            }
        }
    }
private:
    QMap<double,QMap<QString,double>> values_;
};

PanelExperimentos::PanelExperimentos(QWidget* padre)
    : QWidget(padre)
{
    auto* contenido = new QVBoxLayout(this);
    contenido->setContentsMargins(0, 8, 0, 0);
    contenido->setSpacing(10);
    auto* cabecera=new QFrame; cabecera->setObjectName("panel");
    auto* cabeceraLayout=new QHBoxLayout(cabecera);
    cabeceraLayout->setContentsMargins(16,12,16,12);
    auto* textos=new QVBoxLayout; textos->setSpacing(4);
    auto* titulo=new QLabel("Rendimiento de algoritmos"); titulo->setObjectName("heading");
    textos->addWidget(titulo);

    auto* ayuda = new QLabel("Abre el archivo benchmark_summary.csv generado por "
                             "campusroute_benchmark para comparar los tamaños de entrada.");
    ayuda->setWordWrap(true);
    ayuda->setObjectName("muted");
    textos->addWidget(ayuda);
    cabeceraLayout->addLayout(textos,1);

    auto* abrir = new QPushButton("Abrir resumen CSV");
    abrir->setObjectName("primary");
    cabeceraLayout->addWidget(abrir,0,Qt::AlignVCenter);
    contenido->addWidget(cabecera);
    connect(abrir, &QPushButton::clicked, this, &PanelExperimentos::abrirResumen);

    estado_ = new QLabel("Selecciona un archivo para ver las mediciones.");
    estado_->setTextFormat(Qt::PlainText);
    estado_->setWordWrap(true);
    estado_->setObjectName("warning");
    contenido->addWidget(estado_);
    auto* chartPanel=new QFrame; chartPanel->setObjectName("panel");
    auto* chartLayout=new QVBoxLayout(chartPanel); chartLayout->setContentsMargins(12,10,12,10);
    auto* chartTitle=new QLabel("Tiempo de ejecución por tamaño"); chartTitle->setObjectName("heading");
    chartLayout->addWidget(chartTitle);
    auto* chartHint=new QLabel("Cada grupo usa su propia escala lineal. Compara las cifras para evaluar el crecimiento.");
    chartHint->setObjectName("muted"); chartHint->setWordWrap(true); chartLayout->addWidget(chartHint);
    chart_=new BenchmarkChart(chartPanel); chartLayout->addWidget(chart_);
    contenido->addWidget(chartPanel);
    auto* detailTitle=new QLabel("Mediciones detalladas"); detailTitle->setObjectName("heading");
    contenido->addWidget(detailTitle);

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
    tabla_->setShowGrid(false);
    tabla_->horizontalHeader()->setFixedHeight(34);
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
    chart_->setRows({});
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
            if (columna == 0) {
                celda->setForeground(QColor(celdas[0]=="BFS"?"#60a5fa":celdas[0]=="DFS"?"#c4b5fd":"#5eead4"));
                auto font=celda->font(); font.setBold(true); celda->setFont(font);
            }
            tabla_->setItem(fila, indice, celda);
        }
    }
    chart_->setRows(filas);
    estado_->setText(filas.size() == 9 ? "Experimento completo · tres tamaños de cuadrícula"
                                       : "Prueba rápida · cuadrícula de 10 × 10");
}
