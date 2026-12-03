#include <QApplication>
#include <QMainWindow>
#include <QSurfaceFormat>
#include <QDebug>

#include "viewport.h"

int main(int argc, char* argv[])
{
    QSurfaceFormat format;
    format.setVersion(4, 1);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);
    QSurfaceFormat::setDefaultFormat(format);

    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("Voxel Studio");
    window.resize(1280, 800);
    window.setCentralWidget(new Viewport);
    window.show();

    return app.exec();
}