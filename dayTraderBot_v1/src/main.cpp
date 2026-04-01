#include <QApplication>

#include "app/MainWindow.h"

int main(int argc, char* argv[])
{
    // QApplication owns the Qt event loop and is required for any Qt Widgets app.
    QApplication app(argc, argv);

    // Create and show the main window.
    MainWindow window;
    window.show();

    // Enter the event loop so the GUI stays interactive.
    return app.exec();
}
