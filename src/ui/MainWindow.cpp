#include "ui/MainWindow.h"

#include "algorithms/BFS.h"
#include "algorithms/DFS.h"
#include "algorithms/Dijkstra.h"
#include "ui/GraphView.h"
#include "ui/PanelExperimentos.h"
#include "ui/UiStyle.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QFile>
#include <QGraphicsDropShadowEffect>
#include <QGuiApplication>
#include <QHeaderView>
#include <QListView>
#include <QLocale>
#include <QScreen>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QSlider>
#include <QStackedWidget>
#include <QStyledItemDelegate>
#include <QTableWidget>
#include <QTimer>
#include <QVBoxLayout>

#include <exception>

namespace {
const std::array<QString, 3> names{"BFS", "DFS", "Dijkstra"};
constexpr int defaultDestination = 4;
constexpr int defaultAlgorithm = 2;
constexpr int defaultSpeed = 10;

QString ids(const std::vector<int>& vertices)
{
    QStringList letters;
    for (int vertex : vertices)
        letters << QString(QChar('A' + vertex));
    return letters.join(" → ");
}

QString metricTime(double microseconds)
{
    return QLocale(QLocale::Spanish, QLocale::Colombia).toString(microseconds, 'f', 3);
}

class Sidebar final : public QWidget
{
public:
    Sidebar() : image_(":/images/aside-background.png")
    {
        setMinimumWidth(167);
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#090f1c"));
        const qreal imageHeight = width() * 2.46;
        const QRectF photo(0, height() - imageHeight, width(), imageHeight);
        if (!image_.isNull()) {
            QSizeF crop = photo.size();
            crop.scale(image_.size(), Qt::KeepAspectRatio);
            const QRectF source((image_.width() - crop.width()) / 2,
                                image_.height() - crop.height(), crop.width(), crop.height());
            painter.setRenderHint(QPainter::SmoothPixmapTransform);
            painter.drawPixmap(photo, image_, source);
        }
        QLinearGradient shade(0, photo.top(), width() * .38, height());
        shade.setColorAt(0, QColor("#090f1c"));
        shade.setColorAt(.38, QColor(9, 15, 28, 224));
        shade.setColorAt(.67, QColor(9, 15, 28, 72));
        shade.setColorAt(1, QColor(9, 15, 28, 18));
        painter.fillRect(photo, shade);
        painter.setPen(QColor("#29394f"));
        painter.drawLine(width() - 1, 0, width() - 1, height());
    }

private:
    const QPixmap image_;
};

QLabel* metricCard(QHBoxLayout* parent, const QString& title,
                   const QString& symbol, const char* tone)
{
    auto* card = new QFrame;
    card->setObjectName("metricCard");
    card->setProperty("tone", tone);
    card->setMinimumHeight(72);
    auto* row = new QHBoxLayout(card);
    row->setContentsMargins(9, 7, 9, 7);
    row->setSpacing(6);
    row->addWidget(ui::iconLabel(symbol, 21));
    auto* values = new QVBoxLayout;
    values->setSpacing(1);
    auto* caption = ui::label(title, "metricTitle");
    auto* value = ui::label("—", "metricValue");
    caption->setAlignment(Qt::AlignCenter);
    value->setAlignment(Qt::AlignCenter);
    value->setAccessibleName(title);
    values->addWidget(caption);
    values->addWidget(value);
    row->addLayout(values, 1);
    parent->addWidget(card, 1);
    return value;
}

void divider(QVBoxLayout* box)
{
    auto* rule = new QFrame;
    rule->setObjectName("divider");
    rule->setFixedHeight(1);
    box->addWidget(rule);
}

void addLabeledCombo(QVBoxLayout* box, const QString& name, QComboBox* combo)
{
    auto* pair = new QVBoxLayout;
    pair->setSpacing(4);
    auto* caption = ui::label(name, "muted");
    caption->setBuddy(combo);
    combo->setAccessibleName(name);
    combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    combo->setMinimumContentsLength(12);
    combo->setView(new QListView);
    pair->addWidget(caption);
    pair->addWidget(combo);
    box->addLayout(pair);
}

class ComparisonDelegate final : public QStyledItemDelegate
{
public:
    explicit ComparisonDelegate(QTableWidget* table) : QStyledItemDelegate(table), table_(table) {}

    void paint(QPainter* painter, const QStyleOptionViewItem& option,
               const QModelIndex& index) const override
    {
        if (!option.state.testFlag(QStyle::State_Selected)) {
            QStyledItemDelegate::paint(painter, option, index);
            return;
        }

        const QRect first = table_->visualRect(index.siblingAtColumn(0));
        const QRect last = table_->visualRect(index.siblingAtColumn(table_->columnCount() - 1));
        const QRectF row = QRectF(first.united(last)).adjusted(.5, .5, -.5, -.5);
        painter->save();
        painter->setClipRect(option.rect.adjusted(0, 0, 1, 1));
        painter->setRenderHint(QPainter::Antialiasing);
        QLinearGradient fill(row.topLeft(), row.bottomRight());
        fill.setColorAt(0, QColor("#0c5148"));
        fill.setColorAt(1, QColor("#0b352f"));
        painter->setBrush(fill);
        painter->setPen(QColor("#00d9ae"));
        painter->drawRoundedRect(row, 7, 7);

        QStyleOptionViewItem cell(option);
        initStyleOption(&cell, index);
        cell.font.setWeight(QFont::DemiBold);
        painter->setFont(cell.font);
        painter->setPen(QColor("#e6fff8"));
        const QRect value = cell.rect.adjusted(8, 0, -8, 0);
        painter->drawText(value, cell.displayAlignment,
                          painter->fontMetrics().elidedText(cell.text, Qt::ElideRight, value.width()));
        painter->restore();
    }

private:
    const QTableWidget* table_;
};

QWidget* aboutPage()
{
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    auto* panel = ui::panel();
    auto* content = new QVBoxLayout(panel);
    content->setContentsMargins(24, 22, 24, 22);
    auto* heading = ui::heading("Acerca de CampusRoute", "info");
    heading->addStretch();
    content->addLayout(heading);
    auto* description = ui::label("CampusRoute permite explorar un campus simulado y comparar "
        "cómo BFS, DFS y Dijkstra recorren el mismo grafo.");
    description->setWordWrap(true);
    content->addWidget(description);
    auto* details = ui::label("12 lugares · 12 conexiones no dirigidas · distancias simuladas en metros", "muted");
    details->setWordWrap(true);
    content->addWidget(details);
    layout->addWidget(panel);
    layout->addStretch();
    return page;
}
}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), graph_(campusroute::makeCampusGraph())
{
    setWindowTitle("CampusRoute | University Pathfinding Lab");
    setMinimumSize(1080, 560);
    const QSize preferred(1366, 768);
    const auto* screen = QGuiApplication::primaryScreen();
    resize(screen ? preferred.boundedTo(screen->availableGeometry().size() - QSize(16, 40))
                  : preferred);

    QFile style(":/styles/campusroute.qss");
    if (style.open(QIODevice::ReadOnly))
        setStyleSheet(QString::fromUtf8(style.readAll()));

    auto* root = new QWidget;
    root->setObjectName("root");
    setCentralWidget(root);
    auto* main = new QHBoxLayout(root);
    main->setContentsMargins(0, 0, 0, 0);
    main->setSpacing(0);

    auto* sidebar = new Sidebar;
    auto* navigation = new QVBoxLayout(sidebar);
    navigation->setContentsMargins(9, 22, 9, 12);
    navigation->setSpacing(8);
    navigation->addWidget(ui::iconLabel("university", 46), 0, Qt::AlignHCenter);
    auto* brand = ui::label("Campus<span style='color:#00ead0'>Route</span>", "brand");
    brand->setAlignment(Qt::AlignCenter);
    navigation->addWidget(brand);
    auto* tagline = ui::label("UNIVERSITY PATHFINDING LAB", "tagline");
    tagline->setAlignment(Qt::AlignCenter);
    navigation->addWidget(tagline);
    navigation->addSpacing(17);
    auto* navItems = new QVBoxLayout;
    navItems->setContentsMargins(7, 0, 5, 0);
    navItems->setSpacing(8);
    navigation->addLayout(navItems);

    auto* pages = new QStackedWidget;
    auto* navGroup = new QButtonGroup(sidebar);
    const std::array<QString, 3> pageNames{"Campus", "Experimentos", "Acerca de"};
    const std::array<QString, 3> pageIcons{"map", "chart", "info"};
    for (int i = 0; i < static_cast<int>(pageNames.size()); ++i) {
        auto* item = ui::button(pageNames[i], pageIcons[i], "nav", 20);
        item->setCheckable(true);
        navGroup->addButton(item, i);
        navItems->addWidget(item);
    }
    navGroup->button(0)->setChecked(true);
    navigation->addStretch();
    main->addWidget(sidebar, 14);

    auto* workspace = new QWidget;
    auto* workspaceLayout = new QVBoxLayout(workspace);
    workspaceLayout->setContentsMargins(14, 9, 14, 13);
    workspaceLayout->addWidget(pages);
    main->addWidget(workspace, 86);
    pages->addWidget(makeCampusPage());
    pages->addWidget(new PanelExperimentos);
    pages->addWidget(aboutPage());
    connect(navGroup, &QButtonGroup::idClicked, pages, &QStackedWidget::setCurrentIndex);

    timer_ = new QTimer(this);
    connect(timer_, &QTimer::timeout, this, &MainWindow::advanceReplay);
    connect(origin_, &QComboBox::currentIndexChanged, this, &MainWindow::reset);
    connect(destination_, &QComboBox::currentIndexChanged, this, &MainWindow::reset);
    connect(algorithm_, &QComboBox::currentIndexChanged, this, [this] {
        stopReplay();
        showResult();
    });
    map_->onVertexSelected = [this](int vertex, bool setOrigin) {
        (setOrigin ? origin_ : destination_)->setCurrentIndex(vertex);
    };
    reset();
}

QWidget* MainWindow::makeCampusPage()
{
    auto* page = new QWidget;
    auto* layout = new QHBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(13);
    layout->addWidget(makeControls(), 22);

    auto* right = new QVBoxLayout;
    right->setSpacing(10);
    right->addWidget(makeMapPanel(), 5);
    auto* cards = new QHBoxLayout;
    cards->setSpacing(9);
    metrics_ = {
        metricCard(cards, "Distancia", "distance", "purple"),
        metricCard(cards, "Conexiones", "connections", "blue"),
        metricCard(cards, "Visitados", "visited", "mint"),
        metricCard(cards, "Adyacencias", "layers", "amber"),
        metricCard(cards, "Tiempo (µs)", "clock", "gold")
    };
    right->addLayout(cards);
    right->addWidget(makeComparison(), 2);
    layout->addLayout(right, 78);
    return page;
}

QFrame* MainWindow::makeControls()
{
    auto* panel = ui::panel();
    panel->setMinimumWidth(252);
    auto* shell = new QVBoxLayout(panel);
    shell->setContentsMargins(15, 13, 15, 10);

    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto* body = new QWidget;
    body->setObjectName("controlsBody");
    auto* controls = new QVBoxLayout(body);
    controls->setContentsMargins(0, 0, 0, 0);
    controls->setSpacing(8);
    scroll->setWidget(body);
    scroll->viewport()->setAutoFillBackground(false);
    shell->addWidget(scroll);

    auto* title = ui::heading("Planificar ruta", "route");
    title->addStretch();
    controls->addLayout(title);
    controls->addSpacing(4);

    origin_ = new QComboBox;
    destination_ = new QComboBox;
    algorithm_ = new QComboBox;
    origin_->setObjectName("originPicker");
    destination_->setObjectName("destinationPicker");
    algorithm_->setObjectName("algorithmPicker");
    for (int vertex = 0; vertex < static_cast<int>(graph_.size()); ++vertex) {
        const QString name = QString(QChar('A' + vertex)) + " - " +
                             QString::fromStdString(graph_.name(vertex));
        origin_->addItem(ui::icon("pin"), name);
        destination_->addItem(ui::icon("flag"), name);
    }
    const QIcon settings = ui::icon("settings");
    algorithm_->addItem(settings, "BFS — Menos conexiones");
    algorithm_->addItem(settings, "DFS — Exploración");
    algorithm_->addItem(settings, "Dijkstra — Menor distancia");
    destination_->setCurrentIndex(defaultDestination);
    algorithm_->setCurrentIndex(defaultAlgorithm);
    addLabeledCombo(controls, "Origen", origin_);
    addLabeledCombo(controls, "Destino", destination_);
    addLabeledCombo(controls, "Algoritmo", algorithm_);

    auto* run = ui::button("Calcular ruta", "play", "primary");
    auto* glow = new QGraphicsDropShadowEffect(run);
    glow->setColor(QColor(0, 226, 180, 88));
    glow->setBlurRadius(15);
    glow->setOffset(0);
    run->setGraphicsEffect(glow);
    auto* clear = ui::button("Reiniciar", "reset");
    clear->setObjectName("resetRoute");
    controls->addSpacing(4);
    controls->addWidget(run);
    controls->addWidget(clear);

    controls->addSpacing(5);
    divider(controls);
    auto* replayTitle = ui::heading("Reproducción del recorrido", "playPurple", "section", 18);
    replayTitle->setSpacing(7);
    replayTitle->addStretch();
    controls->addLayout(replayTitle);

    auto* replayRow = new QHBoxLayout;
    replayRow->setSpacing(7);
    replay_ = ui::button("Reproducir visitas", "playPurple", "replay", 13);
    pause_ = ui::button("Pausar", "pause", "pauseReplay", 13);
    pause_->setMinimumWidth(78);
    replayRow->addWidget(replay_, 1);
    replayRow->addWidget(pause_);
    controls->addLayout(replayRow);

    auto* speedRow = new QHBoxLayout;
    speedRow->addWidget(ui::label("Velocidad", "muted"), 1);
    speedValue_ = ui::label("1,0×");
    speedValue_->setObjectName("speedValue");
    speedRow->addWidget(speedValue_);
    controls->addLayout(speedRow);
    speed_ = new QSlider(Qt::Horizontal);
    speed_->setObjectName("replaySpeed");
    speed_->setAccessibleName("Velocidad de reproducción");
    speed_->setRange(5, 20);
    speed_->setValue(defaultSpeed);
    controls->addWidget(speed_);

    controls->addSpacing(5);
    divider(controls);
    const std::array<std::pair<const char*, const char*>, 4> legend{{
        {"dotBlue", "Exploración"}, {"dotAmber", "Destino"},
        {"dotGreen", "Ruta calculada"}, {"dash", "No dirigido"}
    }};
    auto* legendBox = new QVBoxLayout;
    legendBox->setSpacing(5);
    for (const auto& [symbol, name] : legend) {
        auto* row = ui::heading(QString::fromUtf8(name), symbol, "muted", 16);
        row->addStretch();
        legendBox->addLayout(row);
    }
    controls->addLayout(legendBox);
    controls->addStretch();
    status_ = ui::label({}, "status");
    status_->setWordWrap(true);
    status_->setAccessibleName("Estado de la consulta");
    controls->addWidget(status_);

    connect(run, &QPushButton::clicked, this, &MainWindow::execute);
    connect(clear, &QPushButton::clicked, this, [this] {
        const QSignalBlocker originSignal(origin_), destinationSignal(destination_), algorithmSignal(algorithm_);
        origin_->setCurrentIndex(0);
        destination_->setCurrentIndex(defaultDestination);
        algorithm_->setCurrentIndex(defaultAlgorithm);
        speed_->setValue(defaultSpeed);
        reset();
    });
    connect(replay_, &QPushButton::clicked, this, &MainWindow::startReplay);
    connect(pause_, &QPushButton::clicked, this, [this] {
        const bool running = timer_->isActive();
        if (running)
            timer_->stop();
        else
            timer_->start(replayInterval());
        pause_->setText(running ? "Continuar" : "Pausar");
        pause_->setIcon(ui::icon(running ? "playPurple" : "pause"));
        status_->setText(running ? "Reproducción en pausa" : "Reproduciendo visitas…");
    });
    connect(speed_, &QSlider::valueChanged, this, [this](int value) {
        speedValue_->setText(QLocale(QLocale::Spanish).toString(value / 10.0, 'f', 1) + "×");
        if (timer_->isActive())
            timer_->setInterval(replayInterval());
    });
    return panel;
}

QFrame* MainWindow::makeMapPanel()
{
    auto* panel = ui::panel();
    auto* layout = new QVBoxLayout(panel);
    layout->setContentsMargins(10, 7, 10, 8);
    layout->setSpacing(6);
    auto* title = ui::heading("Mapa del campus", "map", "heading", 23);
    title->addStretch();
    auto* modes = new QButtonGroup(panel);
    auto* nodes = ui::button("Vista de nodos", "route", "segment", 17);
    auto* campus = ui::button("Vista del campus", "mapMuted", "segment", 17);
    nodes->setMinimumWidth(151);
    campus->setMinimumWidth(151);
    nodes->setCheckable(true);
    campus->setCheckable(true);
    modes->addButton(nodes, 0);
    modes->addButton(campus, 1);
    nodes->setChecked(true);
    title->addWidget(nodes);
    title->addWidget(campus);
    layout->addLayout(title);

    map_ = new GraphView(graph_);
    layout->addWidget(map_, 1);
    connect(modes, &QButtonGroup::idClicked, map_, [this](int mode) {
        map_->setMode(mode == 0 ? GraphView::Mode::Nodes : GraphView::Mode::Campus);
    });
    return panel;
}

QFrame* MainWindow::makeComparison()
{
    auto* panel = ui::panel();
    auto* layout = new QVBoxLayout(panel);
    layout->setContentsMargins(11, 8, 11, 10);
    layout->setSpacing(8);
    auto* title = ui::heading("Comparación para la misma consulta", "comparison", "heading", 21);
    title->addStretch();
    layout->addLayout(title);

    comparison_ = new QTableWidget(3, 7);
    comparison_->setObjectName("routeComparison");
    comparison_->setHorizontalHeaderLabels({
        "Algoritmo", "Ruta", "Distancia", "Conexiones", "Visitados", "Adyacencias", "Tiempo (µs)"
    });
    comparison_->verticalHeader()->hide();
    comparison_->verticalHeader()->setMinimumSectionSize(32);
    comparison_->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    comparison_->horizontalHeader()->setFixedHeight(32);
    comparison_->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    comparison_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    comparison_->horizontalHeader()->setMinimumSectionSize(72);
    comparison_->setMinimumHeight(132);
    comparison_->horizontalHeaderItem(1)->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    comparison_->setItemDelegate(new ComparisonDelegate(comparison_));
    comparison_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    comparison_->setSelectionBehavior(QAbstractItemView::SelectRows);
    comparison_->setSelectionMode(QAbstractItemView::NoSelection);
    comparison_->setFocusPolicy(Qt::NoFocus);
    comparison_->setAlternatingRowColors(true);
    comparison_->setWordWrap(false);
    layout->addWidget(comparison_, 1);
    return panel;
}

void MainWindow::stopReplay()
{
    timer_->stop();
    pause_->setEnabled(false);
    pause_->setText("Pausar");
    pause_->setIcon(ui::icon("pause"));
}

void MainWindow::reset()
{
    stopReplay();
    hasResults_ = false;
    replay_->setEnabled(false);
    status_->setText("Clic en un nodo para elegir el destino. Mayús + clic para elegir el origen.");
    status_->setToolTip({});
    for (auto* metric : metrics_)
        metric->setText("—");
    map_->showState(origin_->currentIndex(), destination_->currentIndex(), {}, {});
    updateComparison();
}

void MainWindow::execute()
{
    stopReplay();
    try {
        const int a = origin_->currentIndex();
        const int b = destination_->currentIndex();
        results_[0] = campusroute::bfs(graph_, a, b);
        results_[1] = campusroute::dfs(graph_, a, b);
        results_[2] = campusroute::dijkstra(graph_, a, b);
        hasResults_ = true;
        replay_->setEnabled(true);
        updateComparison();
        showResult();
    } catch (const std::exception& error) {
        reset();
        status_->setText("Error al calcular la ruta. " + QString::fromUtf8(error.what()));
    }
}

void MainWindow::showResult()
{
    if (!hasResults_)
        return;
    const int selected = algorithm_->currentIndex();
    const auto& result = results_[selected];
    status_->setText(result.reachable ? "Ruta encontrada" : "Destino inalcanzable");
    status_->setToolTip("Orden de visita: " + ids(result.visitOrder));
    for (int i = 0; i < static_cast<int>(metrics_.size()); ++i)
        metrics_[i]->setText(comparison_->item(selected, i + 2)->text());

    comparison_->clearSelection();
    const QItemSelection row(comparison_->model()->index(selected, 0),
                             comparison_->model()->index(selected, comparison_->columnCount() - 1));
    comparison_->selectionModel()->select(row, QItemSelectionModel::Select);
    map_->showState(origin_->currentIndex(), destination_->currentIndex(), result.visitOrder, result.path);
}

void MainWindow::updateComparison()
{
    comparison_->clearSelection();
    for (int row = 0; row < comparison_->rowCount(); ++row) {
        const auto& result = results_[row];
        const QString dash = "—";
        std::array<QString, 7> data{names[row], dash, dash, dash, dash, dash, dash};
        if (hasResults_) {
            data[1] = result.reachable ? ids(result.path) : QString("Inalcanzable");
            data[2] = result.reachable ? QString::number(result.totalDistance) + " m" : dash;
            data[3] = result.reachable ? QString::number(result.connections) : dash;
            data[4] = QString::number(result.visitedVertices);
            data[5] = QString::number(result.examinedEdges);
            data[6] = metricTime(result.executionTimeUs);
        }
        for (int column = 0; column < comparison_->columnCount(); ++column) {
            auto* item = new QTableWidgetItem(data[column]);
            if (column == 1)
                item->setToolTip(data[column]);
            if (column >= 2)
                item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            comparison_->setItem(row, column, item);
        }
    }
}

int MainWindow::replayInterval() const
{
    return 6000 / speed_->value();
}

void MainWindow::startReplay()
{
    if (!hasResults_)
        return;
    stopReplay();
    step_ = 0;
    pause_->setEnabled(true);
    advanceReplay();
    if (pause_->isEnabled())
        timer_->start(replayInterval());
}

void MainWindow::advanceReplay()
{
    const auto& result = results_[algorithm_->currentIndex()];
    if (step_ >= result.visitOrder.size()) {
        stopReplay();
        showResult();
        return;
    }
    ++step_;
    const std::vector<int> partial(result.visitOrder.begin(), result.visitOrder.begin() + step_);
    map_->showState(origin_->currentIndex(), destination_->currentIndex(), partial, {});
    status_->setText(QString("Visita %1 de %2").arg(step_).arg(result.visitOrder.size()));
    status_->setToolTip("Orden de visita: " + ids(partial));
}
