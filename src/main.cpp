#include <QApplication>
#include <QStyleFactory>
#include <QTimer>
#include "ui/MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("CampusRoute");
    QApplication::setStyle(QStyleFactory::create("Fusion"));

    MainWindow window;
    window.show();
    if (app.arguments().contains("--smoke-test"))
        QTimer::singleShot(500, &app, &QApplication::quit);
    return app.exec();
}
