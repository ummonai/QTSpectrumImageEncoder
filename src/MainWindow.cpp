#include "MainWindow.h"

#include "DrawingCanvas.h"
#include "EncoderParametersWidget.h"
#include "SpectrumEncoder.h"
#include "WavWriter.h"

#include <QApplication>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QVBoxLayout>

#include <filesystem>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle(tr("QTSpectrumImageEncoder"));
    resize(1200, 480);

    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    m_canvas = new DrawingCanvas(central);
    layout->addWidget(m_canvas, 1);

    auto* controlsLayout = new QHBoxLayout;

    m_parameters = new EncoderParametersWidget(central);
    controlsLayout->addWidget(m_parameters, 1);

    auto* convertButton = new QPushButton(tr("Convert"), central);
    convertButton->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
    connect(convertButton, &QPushButton::clicked, this, &MainWindow::convert);
    controlsLayout->addWidget(convertButton);

    layout->addLayout(controlsLayout);

    setCentralWidget(central);
    statusBar();
}

void MainWindow::convert()
{
    const QString path = QFileDialog::getSaveFileName(this, tr("Save WAV file"), QStringLiteral("output.wav"), tr("WAV files (*.wav)"));
    if (path.isEmpty())
        return;

    QApplication::setOverrideCursor(Qt::WaitCursor);

    const SpectrumEncoder encoder(m_parameters->parameters());
    const std::vector<int16_t> samples = encoder.encode(m_canvas->image());
    const bool saved = wav::writeMono16(std::filesystem::path(path.toStdWString()), samples, encoder.parameters().sampleRate);

    QApplication::restoreOverrideCursor();

    if (!saved) {
        QMessageBox::critical(this, tr("Convert"), tr("Could not write %1").arg(path));
        return;
    }

    const double seconds = samples.size() / static_cast<double>(encoder.parameters().sampleRate);
    statusBar()->showMessage(tr("Saved %1 (%2 s)").arg(path).arg(seconds, 0, 'f', 1));
}
