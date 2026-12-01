#include "MainWindow.h"

#include "DrawingCanvas.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle(tr("QTSpectrumImageEncoder"));
    resize(800, 600);

    setCentralWidget(new DrawingCanvas(this));
}
