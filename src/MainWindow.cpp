#include "MainWindow.h"

#include <QLabel>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle(tr("QT Spectrum Image Encoder"));
    resize(800, 600);

    auto* label = new QLabel(tr("Hello Qt %1").arg(QT_VERSION_STR), this);
    label->setAlignment(Qt::AlignCenter);
    setCentralWidget(label);
}
