#include "MiniCTViewer.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MiniCTViewer window;
    window.show();
    return app.exec();
}
