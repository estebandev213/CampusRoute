#include "ui/MainWindow.h"
#include "ui/GraphView.h"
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
#include <QTableWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>
#include <QStringList>
#include <QFont>
#include <QApplication>
#include <QAbstractItemView>
#include <exception>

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
    auto* box=new QVBoxLayout(card);
    box->setContentsMargins(12,10,12,10);
    box->addWidget(text(title,"muted"));
    auto* value=text("—","metric");
    box->addWidget(value);
    layout->addWidget(card,0,column);
    return value;
}
const char* kWindowStyle=R"(
QMainWindow,QWidget#root { background:#0f172a; color:#e2e8f0; }
QWidget { font-family:'Segoe UI'; font-size:13px; color:#e2e8f0; }
QFrame#panel { background:#1e293b; border:1px solid #334155; border-radius:12px; }
QLabel#brand { font-size:28px; font-weight:700; color:#34d399; }
QLabel#heading { font-size:16px; font-weight:600; }
QLabel#muted { color:#94a3b8; font-size:11px; }
QLabel#metric { color:#f1f5f9; font-size:19px; font-weight:700; }
QLabel#route { color:#6ee7b7; font-size:20px; font-weight:600; }
QComboBox,QPushButton { background:#26364c; border:1px solid #475569; border-radius:7px; padding:8px 10px; }
QComboBox QAbstractItemView { background:#1e293b; selection-background-color:#176b55; }
QPushButton:hover { background:#334b64; }
QPushButton#primary { background:#0e755b; border-color:#10b981; font-weight:600; }
QPushButton#primary:hover { background:#12836a; }
QPushButton:disabled { color:#64748b; background:#1b283a; border-color:#334155; }
QTableWidget { background:#172338; alternate-background-color:#1e293b; gridline-color:#334155; border:none; }
QHeaderView::section { background:#26364c; color:#cbd5e1; padding:6px; border:0; font-weight:600; }
QSlider::groove:horizontal { height:5px; background:#475569; border-radius:2px; }
QSlider::handle:horizontal { background:#38bdf8; width:14px; margin:-5px 0; border-radius:7px; }
)";
}

MainWindow::MainWindow(QWidget* parent)
    :QMainWindow(parent),graph_(campusroute::makeCampusGraph())
{
    setWindowTitle("CampusRoute | University Pathfinding Lab");
    resize(1280,850);
    setMinimumSize(960,720);
    auto* root=new QWidget;
    root->setObjectName("root");
    root->setStyleSheet(kWindowStyle);
    setCentralWidget(root);
    auto* main=new QVBoxLayout(root);
    main->setContentsMargins(20,16,20,16); main->setSpacing(12);

    auto* header=new QHBoxLayout;
    auto* brand=new QVBoxLayout;
    brand->addWidget(text("CampusRoute","brand"));
    brand->addWidget(text("UNIVERSITY PATHFINDING LAB","muted"));
    header->addLayout(brand); header->addStretch();
    header->addWidget(text("C++17  /  Qt 6   ·   12 vértices  /  12 aristas","muted"));
    main->addLayout(header);

    auto* body=new QHBoxLayout;
    auto* sidebar=panel(); sidebar->setFixedWidth(270);
    auto* controls=new QVBoxLayout(sidebar);
    controls->setContentsMargins(16,16,16,16); controls->setSpacing(9);
    controls->addWidget(text("Planificar ruta","heading"));
    origin_=new QComboBox; destination_=new QComboBox; algorithm_=new QComboBox;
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
    controls->addSpacing(10);
    controls->addWidget(text("Reproducción del recorrido","heading"));
    replay_=new QPushButton("Reproducir visitas"); pause_=new QPushButton("Pausar");
    replay_->setEnabled(false); pause_->setEnabled(false);
    controls->addWidget(replay_); controls->addWidget(pause_);
    controls->addWidget(text("Velocidad","muted"));
    speed_=new QSlider(Qt::Horizontal); speed_->setRange(1,10); speed_->setValue(5);
    controls->addWidget(speed_);
    controls->addStretch();
    controls->addWidget(text("Mapa: clic para destino, Shift + clic para origen. Azul: visitado / origen. Ámbar: destino. Verde: ruta.","muted"));
    controls->addWidget(text("Campus simulado. Distancias en metros; no utiliza GPS.","muted"));
    body->addWidget(sidebar);

    auto* right=new QVBoxLayout;
    auto* mapPanel=panel(); auto* mapLayout=new QVBoxLayout(mapPanel);
    mapLayout->setContentsMargins(12,10,12,10);
    auto* mapTitle=new QHBoxLayout;
    mapTitle->addWidget(text("Mapa del campus","heading")); mapTitle->addStretch();
    mapTitle->addWidget(text("Grafo no dirigido ponderado","muted"));
    mapLayout->addLayout(mapTitle);
    map_=new GraphView(graph_); mapLayout->addWidget(map_,1);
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
    compLayout->addWidget(text("Comparación de algoritmos · mismos origen y destino","heading"));
    comparison_=new QTableWidget(3,6);
    comparison_->setHorizontalHeaderLabels({"Algoritmo","Ruta","Distancia","Conexiones","Visitados","Adyacencias"});
    comparison_->verticalHeader()->hide();
    comparison_->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    comparison_->horizontalHeader()->setSectionResizeMode(1,QHeaderView::Stretch);
    comparison_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    comparison_->setSelectionMode(QAbstractItemView::NoSelection);
    comparison_->setAlternatingRowColors(true);
    comparison_->verticalHeader()->setDefaultSectionSize(25);
    comparison_->setFixedHeight(111);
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
    status_->setText("Selecciona los lugares y ejecuta un algoritmo.");
    route_->setText("—"); order_->setText("Orden de visita: —");
    for(auto* label:{distance_,connections_,visited_,examined_,time_}) label->setText("—");
    map_->showState(origin_->currentIndex(),destination_->currentIndex(),{},{});
    comparison_->clearContents();
    for(int row=0;row<3;++row) {
        comparison_->setItem(row,0,new QTableWidgetItem(names[row]));
        for(int col=1;col<6;++col) comparison_->setItem(row,col,new QTableWidgetItem("—"));
    }
}
void MainWindow::execute()
{
    stopReplay();
    try {
        const int a=origin_->currentIndex(),b=destination_->currentIndex();
        results_[0]=campusroute::bfs(graph_,a,b);
        results_[1]=campusroute::dfs(graph_,a,b);
        results_[2]=campusroute::dijkstra(graph_,a,b);
        hasResults_=true; replay_->setEnabled(true);
        updateComparison(); showResult();
    } catch(const std::exception& e) {
        reset(); status_->setText("Error: "+QString::fromUtf8(e.what()));
    }
}
void MainWindow::showResult()
{
    if(!hasResults_) return;
    const int a=algorithm_->currentIndex(); const auto& r=results_[a];
    status_->setText(names[a]+(r.reachable?" · Ruta encontrada":" · Destino inalcanzable"));
    route_->setText(r.reachable?ids(r.path):QString("No existe una ruta"));
    distance_->setText(r.reachable?QString::number(r.totalDistance)+" m":QString("—"));
    connections_->setText(r.reachable?QString::number(r.connections):QString("—"));
    visited_->setText(QString::number(r.visitedVertices));
    examined_->setText(QString::number(r.examinedEdges));
    time_->setText(QString::number(r.executionTimeUs,'f',2));
    order_->setText("Orden de visita: "+ids(r.visitOrder));
    map_->showState(origin_->currentIndex(),destination_->currentIndex(),r.visitOrder,r.path);
}
void MainWindow::updateComparison()
{
    for(int i=0;i<3;++i){
        const auto& r=results_[i];
        const std::array<QString,6> cells{names[i],r.reachable?ids(r.path):QString("Inalcanzable"),
            r.reachable?QString::number(r.totalDistance)+" m":QString("—"),
            r.reachable?QString::number(r.connections):QString("—"),
            QString::number(r.visitedVertices),QString::number(r.examinedEdges)};
        for(int j=0;j<6;++j) comparison_->setItem(i,j,new QTableWidgetItem(cells[j]));
    }
}
void MainWindow::startReplay()
{
    if(!hasResults_) return;
    stopReplay(); step_=0; pause_->setEnabled(true);
    map_->showState(origin_->currentIndex(),destination_->currentIndex(),{},{});
    status_->setText("Reproducción del orden de visita registrado");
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
