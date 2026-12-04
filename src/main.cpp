#include <QApplication>
#include <QMainWindow>
#include <QSurfaceFormat>
#include <QDebug>

#include "viewport.h"
#include "main_window.h"

int main(int argc, char* argv[])
{
    QSurfaceFormat format;
    format.setVersion(4, 1);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);
    QSurfaceFormat::setDefaultFormat(format);

    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}