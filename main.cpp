#include <QApplication>
#include "mainwindow.h"

/*
 * Titik mulai program (sama seperti method main() di Java).
 */
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MainWindow w;
    w.show();
    return app.exec();
}
