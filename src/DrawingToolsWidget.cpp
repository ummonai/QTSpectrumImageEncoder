#include "DrawingToolsWidget.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QSpinBox>

#include <cmath>

namespace {

constexpr int maxIntensity = 255;

int intensityToPercent(int intensity)
{
    return static_cast<int>(std::lround(intensity * 100.0 / maxIntensity));
}

int percentToIntensity(int percent)
{
    return static_cast<int>(std::lround(percent * maxIntensity / 100.0));
}

}

DrawingToolsWidget::DrawingToolsWidget(QWidget* parent)
    : QGroupBox(tr("Drawing"), parent)
{
    m_penSizeSlider = new QSlider(Qt::Horizontal, this);
    m_penSizeSlider->setRange(1, 64);

    m_penSizeSpinBox = new QSpinBox(this);
    m_penSizeSpinBox->setRange(1, 64);
    m_penSizeSpinBox->setSuffix(tr(" px"));

    m_intensitySlider = new QSlider(Qt::Horizontal, this);
    m_intensitySlider->setRange(0, 100);

    m_intensitySpinBox = new QSpinBox(this);
    m_intensitySpinBox->setRange(0, 100);
    m_intensitySpinBox->setSuffix(tr(" %"));

    auto* clearButton = new QPushButton(tr("Clear"), this);

    auto* penSizeLabel = new QLabel(tr("Pen size"), this);
    penSizeLabel->setBuddy(m_penSizeSpinBox);

    auto* intensityLabel = new QLabel(tr("Intensity"), this);
    intensityLabel->setBuddy(m_intensitySpinBox);

    auto* layout = new QHBoxLayout(this);
    layout->addWidget(penSizeLabel);
    layout->addWidget(m_penSizeSlider, 1);
    layout->addWidget(m_penSizeSpinBox);
    layout->addSpacing(24);
    layout->addWidget(intensityLabel);
    layout->addWidget(m_intensitySlider, 1);
    layout->addWidget(m_intensitySpinBox);
    layout->addSpacing(24);
    layout->addWidget(clearButton);

    connect(m_penSizeSlider, &QSlider::valueChanged, m_penSizeSpinBox, &QSpinBox::setValue);
    connect(m_penSizeSpinBox, &QSpinBox::valueChanged, m_penSizeSlider, &QSlider::setValue);
    connect(m_penSizeSpinBox, &QSpinBox::valueChanged, this, &DrawingToolsWidget::penSizeChanged);

    connect(m_intensitySlider, &QSlider::valueChanged, m_intensitySpinBox, &QSpinBox::setValue);
    connect(m_intensitySpinBox, &QSpinBox::valueChanged, m_intensitySlider, &QSlider::setValue);
    connect(m_intensitySpinBox, &QSpinBox::valueChanged, this, [this](int percent) {
        emit penIntensityChanged(percentToIntensity(percent));
    });

    connect(clearButton, &QPushButton::clicked, this, &DrawingToolsWidget::clearRequested);
}

void DrawingToolsWidget::setPenSize(int size)
{
    m_penSizeSpinBox->setValue(size);
}

void DrawingToolsWidget::setPenIntensity(int intensity)
{
    m_intensitySpinBox->setValue(intensityToPercent(intensity));
}
