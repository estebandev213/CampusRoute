#include "ui/PanelExperimentos.h"
#include "ui/UiStyle.h"

#include <QComboBox>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QHeaderView>
#include <QLocale>
#include <QMap>
#include <QPainterPath>
#include <QSet>
#include <QSignalBlocker>
#include <QStackedWidget>
#include <QTableWidget>
#include <QTextStream>
#include <QVBoxLayout>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace {

constexpr auto encabezado = "algoritmo,vertices,aristas,repeticiones,minimo_us,maximo_us,"
                            "promedio_us,mediana_us,desviacion_us,distancia_m,conexiones,"
                            "visitados,adyacencias";
constexpr std::array columnas{0, 1, 2, 3, 7, 9, 10, 11, 12, 4, 5, 6, 8};
const QStringList algoritmos{"BFS", "DFS", "Dijkstra"};
const std::array<QColor, 3> colores{QColor("#38bdf8"), QColor("#b085ff"), QColor("#00e5bd")};
const QLocale formato(QLocale::Spanish, QLocale::Colombia);
using Mediciones = std::array<double, 3>;
using PorTamano = QMap<double, Mediciones>;

QString numero(double valor)
{
    return formato.toString(valor, 'g', 9);
}

// Keep the summary format, limits and validation from the existing importer.
QString leerResumen(const QString& ruta, QList<QStringList>& filas)
{
    QFile archivo(ruta);
    if (!archivo.open(QIODevice::ReadOnly | QIODevice::Text) || archivo.size() > 16384)
        return "No se pudo leer el archivo como resumen del benchmark.";

    QTextStream entrada(&archivo);
    if (entrada.readLine() != QString::fromLatin1(encabezado))
        return "El encabezado no corresponde al resumen del benchmark.";

    QSet<QString> combinaciones;
    while (!entrada.atEnd()) {
        const auto celdas = entrada.readLine().split(',');
        if (celdas.size() != 13 || filas.size() >= 9 || !algoritmos.contains(celdas[0]))
            return "El resumen contiene una fila inválida.";
        for (int columna = 1; columna < celdas.size(); ++columna) {
            bool valido = false;
            const double valor = celdas[columna].toDouble(&valido);
            const bool esEntero = columna < 4 || columna > 8;
            if (!valido || !std::isfinite(valor) || valor < 0
                || (esEntero && std::floor(valor) != valor))
                return "El resumen contiene una métrica inválida.";
        }
        const auto clave = celdas[0] + ":" + QString::number(celdas[1].toDouble());
        if (combinaciones.contains(clave))
            return "El archivo repite una combinación de algoritmo y tamaño.";
        combinaciones.insert(clave);
        filas.append(celdas);
    }
    if (entrada.status() != QTextStream::Ok || (filas.size() != 3 && filas.size() != 9))
        return "El resumen debe contener las 3 filas de la prueba rápida o las 9 del experimento.";
    return {};
}

PorTamano medianas(const QList<QStringList>& filas)
{
    PorTamano valores;
    for (const auto& fila : filas) {
        const auto tamano = fila[1].toDouble();
        auto it = valores.find(tamano);
        if (it == valores.end())
            it = valores.insert(tamano, {-1, -1, -1});
        it.value()[algoritmos.indexOf(fila[0])] = fila[7].toDouble();
    }
    return valores;
}
} // namespace

class BenchmarkChart final : public QWidget
{
public:
    enum class Tipo { Tiempos, Crecimiento };

    explicit BenchmarkChart(Tipo tipo) : tipo_(tipo)
    {
        setMinimumHeight(155);
        setAccessibleName(tipo == Tipo::Tiempos ? "Medianas por algoritmo" : "Medianas por tamaño del grafo");
    }

    void mostrar(const PorTamano& datos)
    {
        datos_ = datos;
        update();
    }

    void elegirTamano(double tamano)
    {
        tamano_ = tamano;
        update();
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        if (datos_.isEmpty())
            return;

        QPainter pintor(this);
        pintor.setRenderHint(QPainter::Antialiasing);
        pintor.setPen(QColor("#22364d"));
        pintor.setBrush(QColor("#0a1422"));
        pintor.drawRoundedRect(QRectF(rect()).adjusted(.5, .5, -.5, -.5), 10, 10);
        pintor.setFont(QFont("Segoe UI", 9));
        if (tipo_ == Tipo::Tiempos)
            barras(pintor);
        else
            lineas(pintor);
    }

private:
    void barras(QPainter& pintor)
    {
        const auto valores = datos_.value(tamano_, {-1, -1, -1});
        const double maximo = *std::max_element(valores.begin(), valores.end());
        const qreal alto = (height() - 32) / 3.0;
        for (int i = 0; i < algoritmos.size(); ++i) {
            const qreal y = 16 + i * alto;
            pintor.setPen(colores[i]);
            pintor.drawText(QRectF(15, y, width() - 30, 17), Qt::AlignVCenter, algoritmos[i]);
            const double valor = valores[i];
            pintor.setPen(QColor("#e0ecfa"));
            pintor.drawText(QRectF(15, y, width() - 30, 17), Qt::AlignRight | Qt::AlignVCenter,
                            valor < 0 ? QString("—") : numero(valor) + " µs");
            const QRectF pista(15, y + 22, width() - 30, 7);
            pintor.setPen(Qt::NoPen);
            pintor.setBrush(QColor("#23344a"));
            pintor.drawRoundedRect(pista, 3, 3);
            if (valor > 0) {
                pintor.setBrush(colores[i]);
                pintor.drawRoundedRect(QRectF(pista.topLeft(), QSizeF(pista.width() * (valor / maximo), 7)), 3, 3);
            }
        }
    }

    void lineas(QPainter& pintor)
    {
        const QFontMetrics texto(pintor.font());
        double maximo = 0;
        for (const auto& valores : datos_)
            maximo = std::max(maximo, *std::max_element(valores.begin(), valores.end()));
        constexpr int divisiones = 4;
        const double objetivo = maximo >= 1.0 ? maximo / divisiones : .25;
        const double base = std::pow(10.0, std::floor(std::log10(objetivo)));
        const std::array<double, 6> multiplos{1, 2, 2.5, 3, 5, 10};
        const auto paso = std::lower_bound(multiplos.begin(), multiplos.end(), objetivo / base);
        const double intervalo = (paso == multiplos.end() ? 10 : *paso) * base;
        const double escala = intervalo <= std::numeric_limits<double>::max() / divisiones
            ? intervalo * divisiones : maximo;
        const int margen = std::max(54, texto.horizontalAdvance(numero(escala)) + 14);
        const QRectF plano(margen, 25, width() - margen - 38, height() - 61);

        pintor.setPen(QColor("#a6bad5"));
        pintor.drawText(QPointF(9, 13), "µs");
        for (int i = 0; i <= divisiones; ++i) {
            const qreal y = plano.bottom() - plano.height() * i / divisiones;
            pintor.setPen(QColor("#26384c"));
            pintor.drawLine(QPointF(plano.left(), y), QPointF(plano.right(), y));
            pintor.setPen(QColor("#a6bad5"));
            const double etiqueta = escala * (double(i) / divisiones);
            pintor.drawText(QRectF(6, y - 9, margen - 13, 18), Qt::AlignRight | Qt::AlignVCenter,
                            numero(etiqueta));
        }

        const double menor = datos_.firstKey();
        const double mayor = datos_.lastKey();
        const auto xPara = [&](double tamano) {
            return menor == mayor ? plano.center().x()
                : plano.left() + plano.width() * ((tamano - menor) / (mayor - menor));
        };
        qreal bordeAnterior = 0;
        const qreal final = xPara(mayor) - texto.horizontalAdvance(numero(mayor)) / 2.0;
        for (auto it = datos_.cbegin(); it != datos_.cend(); ++it) {
            const double tamano = it.key();
            const auto rotulo = numero(tamano);
            const qreal ancho = texto.horizontalAdvance(rotulo) + 6;
            const QRectF caja(xPara(tamano) - ancho / 2, plano.bottom() + 6, ancho, 18);
            if (tamano == menor || tamano == mayor
                || (caja.left() > bordeAnterior + 4 && caja.right() < final - 4)) {
                pintor.drawText(caja, Qt::AlignCenter, rotulo);
                bordeAnterior = caja.right();
            }
        }

        for (int i = 0; i < algoritmos.size(); ++i) {
            QPainterPath trayectoria;
            QPolygonF puntos;
            bool previo = false;
            for (auto it = datos_.cbegin(); it != datos_.cend(); ++it) {
                const double valor = it.value()[i];
                if (valor >= 0) {
                    const QPointF punto(xPara(it.key()), plano.bottom() - plano.height() * (valor / escala));
                    if (previo)
                        trayectoria.lineTo(punto);
                    else
                        trayectoria.moveTo(punto);
                    puntos << punto;
                }
                previo = valor >= 0;
            }
            pintor.setBrush(Qt::NoBrush);
            pintor.setPen(QPen(colores[i], 2.2, Qt::SolidLine, Qt::RoundCap));
            pintor.drawPath(trayectoria);
            pintor.setBrush(colores[i]);
            pintor.setPen(QPen(QColor("#0a1422"), 1.4));
            for (const auto& punto : puntos)
                pintor.drawEllipse(punto, 4, 4);
        }
    }

    Tipo tipo_;
    PorTamano datos_;
    double tamano_ = 0;
};

PanelExperimentos::PanelExperimentos(QWidget* parent) : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);
    auto* banner = ui::panel();
    auto* encabezadoLayout = new QHBoxLayout(banner);
    encabezadoLayout->setContentsMargins(16, 13, 16, 13);
    encabezadoLayout->setSpacing(14);
    auto* textos = new QVBoxLayout;
    textos->setSpacing(5);
    auto* titulo = ui::heading("Experimentos", "comparison");
    titulo->addStretch();
    textos->addLayout(titulo);
    estado_ = ui::label("Compara los tiempos de BFS, DFS y Dijkstra en diferentes tamaños de grafo.", "muted");
    estado_->setObjectName("benchmarkStatus");
    estado_->setTextFormat(Qt::PlainText);
    estado_->setWordWrap(true);
    textos->addWidget(estado_);
    encabezadoLayout->addLayout(textos, 1);
    auto* abrir = ui::button("Abrir resumen CSV", "upload", "primary");
    encabezadoLayout->addWidget(abrir);
    layout->addWidget(banner);
    connect(abrir, &QPushButton::clicked, this, &PanelExperimentos::abrirResumen);

    contenido_ = new QStackedWidget;
    layout->addWidget(contenido_, 1);
    auto* vacio = ui::panel();
    auto* centro = new QVBoxLayout(vacio);
    centro->setSpacing(9);
    centro->addStretch(5);
    centro->addWidget(ui::iconLabel("file", 46), 0, Qt::AlignHCenter);
    centro->addWidget(ui::label("Todavía no hay mediciones", "heading"), 0, Qt::AlignHCenter);
    centro->addWidget(ui::label("Abre un archivo benchmark_summary.csv para ver los gráficos y la tabla.", "muted"),
                     0, Qt::AlignHCenter);
    centro->addStretch(6);
    contenido_->addWidget(vacio);

    auto* datos = new QWidget;
    auto* datosLayout = new QVBoxLayout(datos);
    datosLayout->setContentsMargins(0, 0, 0, 0);
    datosLayout->setSpacing(10);
    auto* graficos = new QHBoxLayout;
    graficos->setSpacing(10);
    auto* comparacion = ui::panel();
    auto* comparacionLayout = new QVBoxLayout(comparacion);
    comparacionLayout->setContentsMargins(12, 10, 12, 10);
    auto* tiempoTitulo = ui::heading("Medianas por algoritmo", "clock", "section", 18);
    tiempoTitulo->addStretch();
    tamanos_ = new QComboBox;
    tamanos_->setAccessibleName("Tamaño del grafo");
    tiempoTitulo->addWidget(tamanos_);
    comparacionLayout->addLayout(tiempoTitulo);
    tiempos_ = new BenchmarkChart(BenchmarkChart::Tipo::Tiempos);
    comparacionLayout->addWidget(tiempos_, 1);
    graficos->addWidget(comparacion, 4);

    auto* crecimiento = ui::panel();
    auto* crecimientoLayout = new QVBoxLayout(crecimiento);
    crecimientoLayout->setContentsMargins(12, 10, 12, 10);
    auto* crecimientoTitulo = ui::heading("Medianas por tamaño", "connections", "section", 18);
    crecimientoTitulo->addStretch();
    for (int i = 0; i < algoritmos.size(); ++i) {
        auto* serie = ui::label(QString("<span style='color:%1'>●</span> %2")
                                    .arg(colores[i].name(), algoritmos[i]));
        crecimientoTitulo->addWidget(serie);
    }
    crecimientoLayout->addLayout(crecimientoTitulo);
    crecimiento_ = new BenchmarkChart(BenchmarkChart::Tipo::Crecimiento);
    crecimientoLayout->addWidget(crecimiento_, 1);
    crecimientoLayout->addWidget(ui::label("Tamaño del grafo (vértices)", "muted"), 0, Qt::AlignHCenter);
    graficos->addWidget(crecimiento, 6);
    datosLayout->addLayout(graficos, 4);
    connect(tamanos_, &QComboBox::currentIndexChanged, this, [this] {
        tiempos_->elegirTamano(tamanos_->currentData().toDouble());
    });

    auto* detalle = ui::panel();
    auto* detalleLayout = new QVBoxLayout(detalle);
    detalleLayout->setContentsMargins(12, 10, 12, 10);
    auto* detalleTitulo = ui::heading("Mediciones detalladas", "layers");
    detalleTitulo->addStretch();
    detalleLayout->addLayout(detalleTitulo);
    tabla_ = new QTableWidget(0, columnas.size());
    tabla_->setObjectName("benchmarkTable");
    tabla_->setHorizontalHeaderLabels({
        "Algoritmo", "Vértices", "Aristas", "Repeticiones", "Mediana (µs)",
        "Distancia (m)", "Conexiones", "Visitados", "Adyacencias", "Mínimo (µs)",
        "Máximo (µs)", "Promedio (µs)", "Desv. (µs)"
    });
    tabla_->verticalHeader()->hide();
    tabla_->verticalHeader()->setDefaultSectionSize(29);
    tabla_->verticalHeader()->setMinimumSectionSize(27);
    tabla_->horizontalHeader()->setFixedHeight(32);
    tabla_->horizontalHeader()->setMinimumSectionSize(84);
    tabla_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabla_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabla_->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabla_->setAlternatingRowColors(true);
    detalleLayout->addWidget(tabla_, 1);
    datosLayout->addWidget(detalle, 5);
    contenido_->addWidget(datos);
}

void PanelExperimentos::abrirResumen()
{
    const auto ruta = QFileDialog::getOpenFileName(this, "Abrir resultados del benchmark",
        QDir::current().filePath("results/benchmark_summary.csv"), "Archivos CSV (*.csv)");
    if (!ruta.isEmpty())
        cargarResumen(ruta);
}

void PanelExperimentos::cargarResumen(const QString& ruta)
{
    QList<QStringList> filas;
    const auto error = leerResumen(ruta, filas);
    tabla_->setRowCount(0);
    if (!error.isEmpty()) {
        contenido_->setCurrentIndex(0);
        estado_->setText(error);
        return;
    }

    const PorTamano datos = medianas(filas);
    tiempos_->mostrar(datos);
    crecimiento_->mostrar(datos);
    const QSignalBlocker bloqueo(tamanos_);
    tamanos_->clear();
    for (auto it = datos.cbegin(); it != datos.cend(); ++it)
        tamanos_->addItem(numero(it.key()) + " vértices", it.key());
    tiempos_->elegirTamano(tamanos_->currentData().toDouble());

    tabla_->setRowCount(filas.size());
    tabla_->verticalHeader()->setSectionResizeMode(filas.size() == 9 ? QHeaderView::Stretch
                                                                    : QHeaderView::Fixed);
    for (int fila = 0; fila < filas.size(); ++fila) {
        const auto& celdas = filas[fila];
        for (int indice = 0; indice < static_cast<int>(columnas.size()); ++indice) {
            const int columna = columnas[indice];
            const auto valor = columna >= 4 && columna <= 8
                ? formato.toString(celdas[columna].toDouble(), 'f', 3) : celdas[columna];
            auto* celda = new QTableWidgetItem(valor);
            celda->setToolTip(celdas[columna]);
            if (columna == 0) {
                celda->setForeground(colores[algoritmos.indexOf(celdas[0])]);
                auto fuente = celda->font();
                fuente.setBold(true);
                celda->setFont(fuente);
            } else {
                celda->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            }
            tabla_->setItem(fila, indice, celda);
        }
    }
    estado_->setText(QString("%1 resúmenes · %2 tamaños de grafo").arg(filas.size()).arg(datos.size()));
    contenido_->setCurrentIndex(1);
}
