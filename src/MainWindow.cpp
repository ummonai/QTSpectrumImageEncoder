#include "MainWindow.h"

#include "DrawingCanvas.h"
#include "DrawingToolsWidget.h"
#include "EncoderParametersWidget.h"
#include "Spectrogram.h"
#include "SpectrogramView.h"
#include "SpectrumEncoder.h"

#include <QApplication>
#include <QHBoxLayout>
#include <QPushButton>
#include <QStatusBar>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle(tr("QTSpectrumImageEncoder"));
    resize(1200, 800);

    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    m_canvas = new DrawingCanvas(central);

    auto* drawingTools = new DrawingToolsWidget(central);
    drawingTools->setPenSize(m_canvas->penSize());
    drawingTools->setPenIntensity(m_canvas->penIntensity());
    connect(drawingTools, &DrawingToolsWidget::penSizeChanged, m_canvas, &DrawingCanvas::setPenSize);
    connect(drawingTools, &DrawingToolsWidget::penIntensityChanged, m_canvas, &DrawingCanvas::setPenIntensity);
    connect(drawingTools, &DrawingToolsWidget::clearRequested, m_canvas, &DrawingCanvas::clear);
    layout->addWidget(drawingTools);
    layout->addWidget(m_canvas, 1);

    auto* controlsLayout = new QHBoxLayout;

    m_parameters = new EncoderParametersWidget(central);
    controlsLayout->addWidget(m_parameters, 1);

    auto* convertButton = new QPushButton(tr("Convert"), central);
    convertButton->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
    connect(convertButton, &QPushButton::clicked, this, &MainWindow::convert);
    controlsLayout->addWidget(convertButton);

    layout->addLayout(controlsLayout);

    m_spectrogram = new SpectrogramView(central);
    layout->addWidget(m_spectrogram, 1);

    setCentralWidget(central);
    statusBar();
}

void MainWindow::convert()
{
    QApplication::setOverrideCursor(Qt::WaitCursor);

    const SpectrumEncoder encoder(m_parameters->parameters());
    const std::vector<int16_t> samples = encoder.encode(m_canvas->image());
    m_spectrogram->setSpectrogram(computeSpectrogram(samples));

    QApplication::restoreOverrideCursor();

    const double seconds = samples.size() / static_cast<double>(encoder.parameters().sampleRate);
    statusBar()->showMessage(tr("Generated %1 s of audio").arg(locale().toString(seconds, 'f', 1)));
}
