#include "MainWindow.h"

#include "ColorMaps.h"
#include "DrawingCanvas.h"
#include "DrawingToolsWidget.h"
#include "EncoderParametersWidget.h"
#include "ImageWidget.h"
#include "Spectrogram.h"
#include "SpectrogramSettingsWidget.h"
#include "SpectrogramView.h"
#include "SpectrumEncoder.h"
#include "WavWriter.h"
#include "WaveformView.h"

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

    auto* imageWidget = new ImageWidget(central);
    m_canvas->setBackgroundSettings(imageWidget->settings());
    connect(imageWidget, &ImageWidget::imageChanged, m_canvas, &DrawingCanvas::setBackgroundImage);
    connect(imageWidget, &ImageWidget::settingsChanged, m_canvas, &DrawingCanvas::setBackgroundSettings);
    connect(m_canvas, &DrawingCanvas::fittedScaleChanged, imageWidget, &ImageWidget::setFittedScale);
    layout->addWidget(imageWidget);

    layout->addWidget(m_canvas, 2);

    auto* controlsLayout = new QHBoxLayout;

    m_parameters = new EncoderParametersWidget(central);
    controlsLayout->addWidget(m_parameters, 1);

    auto* buttonsLayout = new QVBoxLayout;

    auto* convertButton = new QPushButton(tr("Convert"), central);
    convertButton->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
    connect(convertButton, &QPushButton::clicked, this, &MainWindow::convert);
    buttonsLayout->addWidget(convertButton, 1);

    m_exportWavButton = new QPushButton(tr("Export WAV"), central);
    m_exportWavButton->setEnabled(false);
    connect(m_exportWavButton, &QPushButton::clicked, this, &MainWindow::exportWav);
    buttonsLayout->addWidget(m_exportWavButton);

    controlsLayout->addLayout(buttonsLayout);

    layout->addLayout(controlsLayout);

    m_spectrogram = new SpectrogramView(central);
    layout->addWidget(m_spectrogram, 2);

    m_waveform = new WaveformView(central);
    layout->addWidget(m_waveform, 1);

    m_spectrogramSettings = new SpectrogramSettingsWidget(central);
    connect(m_spectrogramSettings, &SpectrogramSettingsWidget::fftSizeChanged, this, &MainWindow::updateSpectrogram);
    connect(m_spectrogramSettings, &SpectrogramSettingsWidget::windowFunctionChanged, this, &MainWindow::updateSpectrogram);
    connect(m_spectrogramSettings, &SpectrogramSettingsWidget::colorMapChanged, this, &MainWindow::updateColorMap);
    connect(m_spectrogramSettings, &SpectrogramSettingsWidget::exportPngRequested, this, &MainWindow::exportPng);
    layout->addWidget(m_spectrogramSettings);

    connect(m_parameters, &EncoderParametersWidget::sampleRateChanged, this, &MainWindow::updateSpectrogramPixelsPerSecond);

    updateColorMap();
    updateSpectrogramPixelsPerSecond();

    setCentralWidget(central);
    statusBar();
}

void MainWindow::convert()
{
    QApplication::setOverrideCursor(Qt::WaitCursor);

    const SpectrumEncoder encoder(m_parameters->parameters());
    m_samples = encoder.encode(m_canvas->image());
    m_samplesSampleRate = encoder.parameters().sampleRate;
    m_waveform->setSamples(m_samples);
    updateSpectrogram();
    m_exportWavButton->setEnabled(!m_samples.empty());
    m_spectrogramSettings->setExportEnabled(!m_spectrogram->image().isNull());

    QApplication::restoreOverrideCursor();

    const double seconds = m_samples.size() / static_cast<double>(encoder.parameters().sampleRate);
    statusBar()->showMessage(tr("Generated %1 s of audio").arg(locale().toString(seconds, 'f', 1)));
}

SpectrogramParameters MainWindow::spectrogramParameters() const
{
    SpectrogramParameters parameters;
    parameters.fftSize = m_spectrogramSettings->fftSize();
    parameters.hopSize = parameters.fftSize / 4;
    parameters.window = m_spectrogramSettings->windowFunction();
    return parameters;
}

void MainWindow::updateSpectrogram()
{
    updateSpectrogramPixelsPerSecond();

    if (m_samples.empty())
        return;

    m_spectrogram->setSpectrogram(computeSpectrogram(m_samples, spectrogramParameters()));
}

void MainWindow::updateSpectrogramPixelsPerSecond()
{
    const uint32_t sampleRate = m_samples.empty() ? m_parameters->parameters().sampleRate : m_samplesSampleRate;
    m_spectrogramSettings->setPixelsPerSecond(sampleRate / static_cast<double>(spectrogramParameters().hopSize));
}

void MainWindow::exportWav()
{
    const QString path = QFileDialog::getSaveFileName(this, tr("Export WAV"), QStringLiteral("output.wav"), tr("WAV files (*.wav)"));
    if (path.isEmpty())
        return;

    if (!wav::writeMono16(std::filesystem::path(path.toStdWString()), m_samples, m_samplesSampleRate)) {
        QMessageBox::critical(this, tr("Export WAV"), tr("Could not write %1").arg(path));
        return;
    }

    statusBar()->showMessage(tr("Saved %1").arg(path));
}

void MainWindow::exportPng()
{
    const QString path = QFileDialog::getSaveFileName(this, tr("Export PNG"), QStringLiteral("spectrogram.png"), tr("PNG images (*.png)"));
    if (path.isEmpty())
        return;

    if (!m_spectrogram->image().save(path, "PNG")) {
        QMessageBox::critical(this, tr("Export PNG"), tr("Could not write %1").arg(path));
        return;
    }

    statusBar()->showMessage(tr("Saved %1").arg(path));
}

void MainWindow::updateColorMap()
{
    m_spectrogram->setColorTable(colorTable(colorMaps().at(m_spectrogramSettings->colorMapIndex())));
}
