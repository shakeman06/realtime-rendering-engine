#include "ui/mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[]) {
    QSurfaceFormat fmt;
    fmt.setVersion(4, 1);
    fmt.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(fmt);

    QApplication a(argc, argv);

    QCoreApplication::setApplicationName("Realtime Rendering Engine");
    QCoreApplication::setApplicationVersion(QT_VERSION_STR);

    MainWindow w;
    w.initialize();
    w.resize(800, 600);
    w.show();

    int return_val = a.exec();
    w.finish();
    return return_val;
}
