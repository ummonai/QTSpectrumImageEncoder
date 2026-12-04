#include "SpectrogramSettingsWidget.h"

#include "ColorMaps.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

SpectrogramSettingsWidget::SpectrogramSettingsWidget(QWidget* parent)
    : QGroupBox(tr("Spectrogram"), parent)
{
    m_fftSize = new QComboBox(this);
    for (int size : { 256, 512, 1024, 2048, 4096, 8192 })
        m_fftSize->addItem(QString::number(size), size);
    m_fftSize->setCurrentIndex(m_fftSize->findData(1024));

    m_window = new QComboBox(this);
    for (WindowFunction function : windowFunctions())
        m_window->addItem(windowFunctionName(function), static_cast<int>(function));

    m_pixelsPerSecond = new QLineEdit(this);
    m_pixelsPerSecond->setReadOnly(true);
    m_pixelsPerSecond->setEnabled(false);
    m_pixelsPerSecond->setMaximumWidth(90);

    m_colorMap = new QComboBox(this);
    for (const ColorMap& colorMap : colorMaps())
        m_colorMap->addItem(colorMap.name);

    auto* fftSizeLabel = new QLabel(tr("FFT size"), this);
    fftSizeLabel->setBuddy(m_fftSize);

    auto* windowLabel = new QLabel(tr("Window"), this);
    windowLabel->setBuddy(m_window);

    auto* pixelsPerSecondLabel = new QLabel(tr("Pixels per second"), this);
    pixelsPerSecondLabel->setBuddy(m_pixelsPerSecond);

    auto* colorMapLabel = new QLabel(tr("Colors"), this);
    colorMapLabel->setBuddy(m_colorMap);

    auto* layout = new QHBoxLayout(this);
    layout->addWidget(fftSizeLabel);
    layout->addWidget(m_fftSize);
    layout->addSpacing(24);
    layout->addWidget(windowLabel);
    layout->addWidget(m_window);
    layout->addSpacing(24);
    layout->addWidget(pixelsPerSecondLabel);
    layout->addWidget(m_pixelsPerSecond);
    layout->addSpacing(24);
    layout->addWidget(colorMapLabel);
    layout->addWidget(m_colorMap);
    layout->addStretch(1);

    m_exportPng = new QPushButton(tr("Export PNG"), this);
    m_exportPng->setEnabled(false);
    connect(m_exportPng, &QPushButton::clicked, this, &SpectrogramSettingsWidget::exportPngRequested);
    layout->addWidget(m_exportPng);

    connect(m_fftSize, &QComboBox::currentIndexChanged, this, [this] { emit fftSizeChanged(fftSize()); });
    connect(m_window, &QComboBox::currentIndexChanged, this, &SpectrogramSettingsWidget::windowFunctionChanged);
    connect(m_colorMap, &QComboBox::currentIndexChanged, this, &SpectrogramSettingsWidget::colorMapChanged);
}

void SpectrogramSettingsWidget::setExportEnabled(bool enabled)
{
    m_exportPng->setEnabled(enabled);
}

void SpectrogramSettingsWidget::setPixelsPerSecond(double pixelsPerSecond)
{
    m_pixelsPerSecond->setText(locale().toString(pixelsPerSecond, 'f', 1));
}

WindowFunction SpectrogramSettingsWidget::windowFunction() const
{
    return static_cast<WindowFunction>(m_window->currentData().toInt());
}

int SpectrogramSettingsWidget::fftSize() const
{
    return m_fftSize->currentData().toInt();
}

int SpectrogramSettingsWidget::colorMapIndex() const
{
    return m_colorMap->currentIndex();
}
