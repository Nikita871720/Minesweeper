#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QString dataPath = "data"; // default relative path
    if (argc > 1) {
        dataPath = QString::fromLocal8Bit(argv[1]);
    }

    MainWindow mw(dataPath);
    mw.show();

    return app.exec();
}
