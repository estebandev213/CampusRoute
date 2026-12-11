#include "ui/MainWindow.h"
#include "ui/GraphView.h"
#include "ui/PanelExperimentos.h"
#include "algorithms/BFS.h"
#include "algorithms/DFS.h"
#include "algorithms/Dijkstra.h"

#include <QComboBox>
#include <QFrame>
#include <QGridLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QTabWidget>
#include <QTableWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>
#include <QStringList>
#include <QAbstractItemView>
#include <QColor>
#include <QFont>
#include <QBrush>
#include <QSizePolicy>
#include <exception>
#include <utility>

namespace {
const std::array<QString,3> names{"BFS","DFS","Dijkstra"};
QString ids(const std::vector<int>& values)
{
    QStringList result;
    for (int v:values) result<<QString(QChar(static_cast<char>('A'+v)));
    return result.join(" → ");
}
QLabel* text(const QString& s,const char* role=nullptr)
{
    auto* label=new QLabel(s);
    if(role) label->setObjectName(role);
    label->setWordWrap(true);
    return label;
}
QFrame* panel()
{
    auto* frame=new QFrame;
    frame->setObjectName("panel");
    return frame;
}
QLabel* makeMetricCard(QGridLayout* layout,int column,const QString& title)
{
    auto* card=panel();
    card->setObjectName(column == 0 ? "distanceCard" : "metricCard");
    auto* box=new QVBoxLayout(card);
    box->setContentsMargins(14,9,14,9);
    box->setSpacing(3);
    box->addWidget(text(title,"muted"));
    auto* value=text("—","metric");
    box->addWidget(value);
    layout->addWidget(card,0,column);
    return value;
}
const char* kWindowStyle=R"(
QMainWindow,QWidget#root { background:#0b1220; color:#e8eef8; }
QWidget { font-family:'Segoe UI'; font-size:13px; color:#e8eef8; }
QFrame#panel,QFrame#metricCard,QFrame#distanceCard { background:#111c2c; border:1px solid #26364a; border-radius:12px; }
QFrame#distanceCard { background:#102b2b; border-color:#28534c; }
QFrame#divider { background:#26364a; border:none; max-height:1px; }
QLabel { background:transparent; }
QLabel#brand { font-size:29px; font-weight:700; color:#eef5ff; }
QLabel#eyebrow { color:#5eead4; font-size:11px; font-weight:700; letter-spacing:1px; }
QLabel#heading { font-size:17px; font-weight:600; color:#f1f5f9; }
QLabel#muted { color:#a6b5c9; font-size:12px; }
QLabel#warning { color:#cbd5e1; font-size:12px; }
QLabel#metric { color:#f1f5f9; font-size:25px; font-weight:700; }
QFrame#distanceCard QLabel#metric { color:#5eead4; }
QLabel#route { color:#5eead4; font-size:19px; font-weight:600; }
QLabel#chip { background:#122b30; color:#99f6e4; border:1px solid #24504e; border-radius:8px; padding:7px 11px; font-size:12px; }
QComboBox,QPushButton { background:#172538; border:1px solid #33465e; border-radius:7px; padding:4px 10px; min-height:26px; }
QComboBox { padding-right:24px; }
QComboBox::drop-down { subcontrol-origin:padding; subcontrol-position:top right; width:23px; border:0; }
QComboBox QAbstractItemView { background:#172538; color:#e8eef8; selection-background-color:#214b4c; selection-color:#ffffff; border:1px solid #33465e; padding:4px; outline:0; }
QPushButton:hover,QComboBox:hover { background:#20334a; border-color:#56718d; }
QPushButton:pressed { background:#101b2b; }
QPushButton#primary { background:#5eead4; color:#082824; border:1px solid #5eead4; font-weight:700; min-height:30px; }
QPushButton#primary:hover { background:#99f6e4; }
QPushButton#primary:pressed { background:#2dd4bf; }
QPushButton:disabled { color:#74849a; background:#111b29; border-color:#26364a; }
QPushButton:focus,QComboBox:focus { border:1px solid #5eead4; }
QTabWidget::pane { border:0; background:#0b1220; }
QTabBar::tab { color:#a6b5c9; padding:9px 20px; margin-right:5px; border:1px solid transparent; border-radius:7px; font-weight:600; }
QTabBar::tab:selected { color:#99f6e4; background:#142b34; border-color:#28504f; }
QTabBar::tab:hover:!selected { background:#172538; color:#ffffff; }
QTableWidget { background:#111c2c; alternate-background-color:#152235; border:1px solid #26364a; border-radius:6px; selection-background-color:#214b4c; selection-color:#ffffff; outline:0; }
QTableWidget::item { padding:3px 7px; border-bottom:1px solid #26364a; }
QHeaderView::section { background:#1c2b3f; color:#b9c9dd; padding:7px; border:0; border-bottom:1px solid #34475d; font-weight:600; }
QSlider::groove:horizontal { height:5px; background:#33465e; border-radius:2px; }
QSlider::sub-page:horizontal { background:#2dd4bf; border-radius:2px; }
QSlider::handle:horizontal { background:#99f6e4; width:15px; margin:-5px 0; border-radius:7px; }
QToolTip { color:#f1f5f9; background:#172538; border:1px solid #456079; padding:6px; }
)";
}

MainWindow::MainWindow(QWidget* parent)
    :QMainWindow(parent),graph_(campusroute::makeCampusGraph())
{
    setWindowTitle("CampusRoute | University Pathfinding Lab");
    resize(1380,900);
    setMinimumSize(1024,730);
    auto* root=new QWidget;
    root->setObjectName("root");
    root->setStyleSheet(kWindowStyle);
    setCentralWidget(root);
    auto* exterior = new QVBoxLayout(root);
    exterior->setContentsMargins(20, 12, 20, 12);
    exterior->setSpacing(8);

    auto* header=new QHBoxLayout;
    auto* brand=new QVBoxLayout;
    brand->setSpacing(1);
    brand->addWidget(text("CampusRoute","brand"));
    brand->addWidget(text("UNIVERSITY PATHFINDING LAB","eyebrow"));
    header->addLayout(brand); header->addStretch();
    auto* datosCampus = text("Campus simulado  |  12 vértices · 12 aristas", "chip");
    datosCampus->setWordWrap(false);
    header->addWidget(datosCampus);
    exterior->addLayout(header);
    auto* pestanas = new QTabWidget;
    auto* campus = new QWidget;
    pestanas->addTab(campus, "Explorador de rutas");
    pestanas->addTab(new PanelExperimentos, "Experimentos");
    pestanas->setDocumentMode(true);
    exterior->addWidget(pestanas, 1);

    auto* main = new QVBoxLayout(campus);
    main->setContentsMargins(0, 8, 0, 0);
    main->setSpacing(10);

    auto* body=new QHBoxLayout;
    body->setSpacing(12);
    auto* sidebar=panel(); sidebar->setFixedWidth(280);
    auto* controls=new QVBoxLayout(sidebar);
    controls->setContentsMargins(15,12,15,12); controls->setSpacing(6);
    controls->addWidget(text("01 / CONFIGURACIÓN","eyebrow"));
    controls->addWidget(text("Planificar ruta","heading"));
    origin_=new QComboBox; destination_=new QComboBox; algorithm_=new QComboBox;
    origin_->setAccessibleName("Origen");
    destination_->setAccessibleName("Destino");
    algorithm_->setAccessibleName("Algoritmo");
    for(int v=0;v<static_cast<int>(graph_.size());++v){
        const auto name=QString(QChar(static_cast<char>('A'+v)))+" · "+QString::fromStdString(graph_.name(v));
        origin_->addItem(name,v); destination_->addItem(name,v);
    }
    destination_->setCurrentIndex(4);
    algorithm_->addItems({"BFS — Menos conexiones","DFS — Exploración","Dijkstra — Menor distancia"});
    algorithm_->setCurrentIndex(2);
    controls->addWidget(text("Origen","muted")); controls->addWidget(origin_);
    controls->addWidget(text("Destino","muted")); controls->addWidget(destination_);
    controls->addWidget(text("Algoritmo","muted")); controls->addWidget(algorithm_);
    auto* run=new QPushButton("Calcular ruta"); run->setObjectName("primary");
    auto* clear=new QPushButton("Reiniciar");
    controls->addWidget(run); controls->addWidget(clear);
    controls->addSpacing(5);
    auto* divider=new QFrame; divider->setObjectName("divider"); divider->setFixedHeight(1);
    controls->addWidget(divider);
    controls->addWidget(text("02 / SIMULACIÓN","eyebrow"));
    controls->addWidget(text("Reproducción","heading"));
    replay_=new QPushButton("Reproducir visitas"); pause_=new QPushButton("Pausar");
    replay_->setEnabled(false); pause_->setEnabled(false);
    auto* playback=new QHBoxLayout;
    playback->setSpacing(6);
    replay_->setText("Reproducir");
    playback->addWidget(replay_); playback->addWidget(pause_);
    controls->addLayout(playback);
    controls->addWidget(text("Velocidad","muted"));
    speed_=new QSlider(Qt::Horizontal); speed_->setRange(1,10); speed_->setValue(5);
    speed_->setAccessibleName("Velocidad de reproducción");
    controls->addWidget(speed_);
    controls->addStretch();
    controls->addWidget(text("Clic en el mapa para elegir destino. Mayús + clic para elegir origen.", "muted"));
    body->addWidget(sidebar);

    auto* right=new QVBoxLayout;
    right->setSpacing(8);
    auto* mapPanel=panel(); auto* mapLayout=new QVBoxLayout(mapPanel);
    mapLayout->setContentsMargins(12,10,12,10);
    auto* mapTitle=new QHBoxLayout;
    mapTitle->addWidget(text("Mapa del campus","heading")); mapTitle->addStretch();
    auto* tipoGrafo = text("Grafo no dirigido ponderado", "muted");
    tipoGrafo->setWordWrap(false);
    mapTitle->addWidget(tipoGrafo);
    mapLayout->addLayout(mapTitle);
    map_=new GraphView(graph_); mapLayout->addWidget(map_,1);
    auto* legend=new QHBoxLayout;
    for(const auto& entry: {std::pair<const char*,const char*>{"#60a5fa","Origen / visita"}, {"#fbbf24","Destino"}, {"#5eead4","Ruta"}, {"#94a3b8","Sin visitar"}}) {
        auto* dot=text(QString("●  ")+QString::fromUtf8(entry.second),"muted");
        dot->setStyleSheet(QString("color:%1;").arg(entry.first));
        dot->setWordWrap(false); legend->addWidget(dot);
    }
    legend->addStretch(); mapLayout->addLayout(legend);
    right->addWidget(mapPanel,1);

    auto* metrics=new QGridLayout; metrics->setSpacing(7);
    distance_=makeMetricCard(metrics,0,"Distancia");
    connections_=makeMetricCard(metrics,1,"Conexiones");
    visited_=makeMetricCard(metrics,2,"Visitados");
    examined_=makeMetricCard(metrics,3,"Adyacencias");
    time_=makeMetricCard(metrics,4,"Tiempo (µs)");
    right->addLayout(metrics);
    auto* summary=panel(); auto* summaryLayout=new QVBoxLayout(summary);
    summaryLayout->setContentsMargins(12,8,12,8);
    status_=text("Selecciona los lugares y ejecuta un algoritmo.","muted");
    route_=text("—","route");
    order_=text("Orden de visita: —","muted");
    summaryLayout->addWidget(status_); summaryLayout->addWidget(route_); summaryLayout->addWidget(order_);
    right->addWidget(summary);
    body->addLayout(right,1); main->addLayout(body,1);

    auto* compPanel=panel(); auto* compLayout=new QVBoxLayout(compPanel);
    compLayout->setContentsMargins(12,8,12,8);
    compLayout->addWidget(text("Comparación para la misma consulta","heading"));
    comparison_=new QTableWidget(3,7);
    comparison_->setHorizontalHeaderLabels({"Algoritmo","Ruta","Distancia","Conexiones","Visitados","Adyacencias","Tiempo (µs)"});
    comparison_->verticalHeader()->hide();
    comparison_->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    comparison_->horizontalHeader()->setSectionResizeMode(1,QHeaderView::Stretch);
    comparison_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    comparison_->setSelectionMode(QAbstractItemView::NoSelection);
    comparison_->setAlternatingRowColors(true);
    comparison_->setShowGrid(false);
    comparison_->verticalHeader()->setDefaultSectionSize(28);
    comparison_->horizontalHeader()->setFixedHeight(32);
    comparison_->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    comparison_->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    comparison_->setMinimumHeight(comparison_->horizontalHeader()->height()
                                + 3 * comparison_->verticalHeader()->defaultSectionSize() + 8);
    comparison_->setMaximumHeight(comparison_->minimumHeight()+18);
    compLayout->addWidget(comparison_); main->addWidget(compPanel);

    timer_=new QTimer(this);
    connect(timer_,&QTimer::timeout,this,&MainWindow::advanceReplay);
    connect(run,&QPushButton::clicked,this,&MainWindow::execute);
    connect(clear,&QPushButton::clicked,this,[this]{
        origin_->setCurrentIndex(0); destination_->setCurrentIndex(4);
        algorithm_->setCurrentIndex(2); reset();
    });
    connect(origin_,&QComboBox::currentIndexChanged,this,[this]{reset();});
    connect(destination_,&QComboBox::currentIndexChanged,this,[this]{reset();});
    connect(algorithm_,&QComboBox::currentIndexChanged,this,[this]{
        stopReplay(); if(hasResults_) showResult();
    });
    connect(replay_,&QPushButton::clicked,this,&MainWindow::startReplay);
    connect(pause_,&QPushButton::clicked,this,[this]{
        if(timer_->isActive()){timer_->stop();pause_->setText("Continuar");}
        else {timer_->start(1050-speed_->value()*90);pause_->setText("Pausar");}
    });
    connect(speed_,&QSlider::valueChanged,this,[this](int value){
        if(timer_->isActive()) timer_->setInterval(1050-value*90);
    });
    map_->onVertexSelected=[this](int v,bool setOrigin){
        (setOrigin?origin_:destination_)->setCurrentIndex(v);
    };
    reset();
}

void MainWindow::stopReplay()
{
    timer_->stop(); pause_->setEnabled(false); pause_->setText("Pausar");
}
void MainWindow::reset()
{
    stopReplay(); hasResults_=false; replay_->setEnabled(false);
    status_->setStyleSheet({});
    status_->setText("Selecciona los lugares y ejecuta un algoritmo.");
    route_->setText("—"); order_->setText("Orden de visita: —");
    for(auto* label:{distance_,connections_,visited_,examined_,time_}) label->setText("—");
    map_->showState(origin_->currentIndex(),destination_->currentIndex(),{},{});
    comparison_->clearContents();
    for(int row=0;row<3;++row) {
        comparison_->setItem(row,0,new QTableWidgetItem(names[row]));
        for (int columna = 1; columna < comparison_->columnCount(); ++columna) {
            comparison_->setItem(row, columna, new QTableWidgetItem("—"));
        }
    }
}
void MainWindow::execute()
{
    stopReplay();
    try {
        const int origen = origin_->currentIndex();
        const int destino = destination_->currentIndex();
        results_[0] = campusroute::bfs(graph_, origen, destino);
        results_[1] = campusroute::dfs(graph_, origen, destino);
        results_[2] = campusroute::dijkstra(graph_, origen, destino);
        hasResults_=true; replay_->setEnabled(true);
        showResult();
    } catch (const std::exception& error) {
        reset();
        status_->setStyleSheet("color: #fcd34d;");
        status_->setText("Error: " + QString::fromUtf8(error.what()));
    }
}
void MainWindow::showResult()
{
    if(!hasResults_) return;
    const int a=algorithm_->currentIndex(); const auto& r=results_[a];
    status_->setStyleSheet(r.reachable ? QString{} : "color: #fcd34d;");
    status_->setText(names[a]+(r.reachable?" · Ruta encontrada":" · Destino inalcanzable"));
    route_->setText(r.reachable?ids(r.path):QString("No existe una ruta"));
    distance_->setText(r.reachable?QString::number(r.totalDistance)+" m":QString("—"));
    connections_->setText(r.reachable?QString::number(r.connections):QString("—"));
    visited_->setText(QString::number(r.visitedVertices));
    examined_->setText(QString::number(r.examinedEdges));
    time_->setText(QString::number(r.executionTimeUs,'f',2));
    order_->setText("Orden de visita: "+ids(r.visitOrder));
    updateComparison();
    map_->showState(origin_->currentIndex(),destination_->currentIndex(),r.visitOrder,r.path);
}
void MainWindow::updateComparison()
{
    for (int fila = 0; fila < comparison_->rowCount(); ++fila) {
        const auto& resultado = results_[fila];
        const std::array<QString, 7> celdas{
            names[fila], resultado.reachable ? ids(resultado.path) : QString("Inalcanzable"),
            resultado.reachable ? QString::number(resultado.totalDistance) + " m" : QString("—"),
            resultado.reachable ? QString::number(resultado.connections) : QString("—"),
            QString::number(resultado.visitedVertices), QString::number(resultado.examinedEdges),
            QString::number(resultado.executionTimeUs, 'f', 2)
        };
        for (int columna = 0; columna < comparison_->columnCount(); ++columna) {
            auto* celda = new QTableWidgetItem(celdas[columna]);
            if (columna == 1) {
                celda->setToolTip(celdas[columna]);
            } else if (columna > 1) {
                celda->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            }
            if (fila == algorithm_->currentIndex()) {
                celda->setBackground(QBrush(QColor("#163a3a")));
                celda->setForeground(QBrush(QColor("#ccfbf1")));
                if (columna == 0) { auto font=celda->font(); font.setBold(true); celda->setFont(font); }
            }
            comparison_->setItem(fila, columna, celda);
        }
    }
}
void MainWindow::startReplay()
{
    if(!hasResults_) return;
    stopReplay(); step_=0; pause_->setEnabled(true);
    map_->showState(origin_->currentIndex(),destination_->currentIndex(),{},{});
    status_->setStyleSheet({});
    status_->setText("Reproducción del orden de visita registrado");
    order_->setText("Orden de visita: —");
    timer_->start(1050-speed_->value()*90);
}
void MainWindow::advanceReplay()
{
    const auto& r=results_[algorithm_->currentIndex()];
    if(step_>=r.visitOrder.size()){stopReplay();showResult();return;}
    ++step_;
    std::vector<int> partial(r.visitOrder.begin(),r.visitOrder.begin()+step_);
    map_->showState(origin_->currentIndex(),destination_->currentIndex(),partial,{});
    status_->setText("Visita "+QString::number(static_cast<int>(step_))+" / "+QString::number(r.visitedVertices));
    order_->setText("Orden de visita: "+ids(partial));
}
