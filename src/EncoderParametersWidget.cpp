#include "EncoderParametersWidget.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QGridLayout>
#include <QLabel>
#include <QSpinBox>

EncoderParametersWidget::EncoderParametersWidget(QWidget* parent)
    : QGroupBox(tr("Conversion"), parent)
{
    m_outputLength = new QDoubleSpinBox(this);
    m_outputLength->setRange(0.1, 600.0);
    m_outputLength->setDecimals(1);
    m_outputLength->setSuffix(tr(" s"));

    m_lowFrequency = new QDoubleSpinBox(this);
    m_lowFrequency->setDecimals(1);
    m_lowFrequency->setSuffix(tr(" Hz"));

    m_highFrequency = new QDoubleSpinBox(this);
    m_highFrequency->setDecimals(1);
    m_highFrequency->setSuffix(tr(" Hz"));

    m_pixelsPerSecond = new QSpinBox(this);
    m_pixelsPerSecond->setRange(1, 1000);

    m_sampleRate = new QComboBox(this);
    for (int rate : { 22050, 44100, 48000, 96000 })
        m_sampleRate->addItem(tr("%1 kHz").arg(locale().toString(rate / 1000.0)), rate);

    m_performTailoff = new QCheckBox(tr("Tail-off"), this);

    m_tailoffFactor = new QDoubleSpinBox(this);
    m_tailoffFactor->setRange(0.0, 1.0);
    m_tailoffFactor->setSingleStep(0.05);

    m_normalize = new QCheckBox(tr("Normalize"), this);

    m_normalizedPeak = new QDoubleSpinBox(this);
    m_normalizedPeak->setRange(-60.0, 0.0);
    m_normalizedPeak->setDecimals(1);
    m_normalizedPeak->setSingleStep(0.5);
    m_normalizedPeak->setSuffix(tr(" dB"));

    m_logMapping = new QCheckBox(tr("Log mapping"), this);
    m_logMapping->setToolTip(tr("Map pixel brightness to level in decibels instead of linear amplitude"));

    m_logRange = new QDoubleSpinBox(this);
    m_logRange->setRange(10.0, 120.0);
    m_logRange->setDecimals(0);
    m_logRange->setSingleStep(5.0);
    m_logRange->setSuffix(tr(" dB"));
    m_logRange->setToolTip(tr("Level range between the darkest and the brightest non-black pixel"));

    m_randomPhase = new QCheckBox(tr("Random phase"), this);
    m_randomPhase->setToolTip(tr("Start every row with a random phase to avoid vertical stripes and high peaks"));

    auto* layout = new QGridLayout(this);
    auto addField = [this, layout](int row, int column, const QString& label, QWidget* field) {
        auto* fieldLabel = new QLabel(label, this);
        fieldLabel->setBuddy(field);
        layout->addWidget(fieldLabel, row, column * 2, Qt::AlignRight);
        layout->addWidget(field, row, column * 2 + 1);
    };

    addField(0, 0, tr("Output length"), m_outputLength);
    addField(0, 1, tr("Low frequency"), m_lowFrequency);
    addField(0, 2, tr("High frequency"), m_highFrequency);
    addField(0, 3, tr("Pixels per second"), m_pixelsPerSecond);
    addField(1, 0, tr("Sample rate"), m_sampleRate);
    layout->addWidget(m_randomPhase, 0, 8);
    layout->addWidget(m_performTailoff, 1, 2, Qt::AlignRight);
    layout->addWidget(m_tailoffFactor, 1, 3);
    layout->addWidget(m_normalize, 1, 4, Qt::AlignRight);
    layout->addWidget(m_normalizedPeak, 1, 5);
    layout->addWidget(m_logMapping, 1, 6, Qt::AlignRight);
    layout->addWidget(m_logRange, 1, 7);

    connect(m_sampleRate, &QComboBox::currentIndexChanged, this, &EncoderParametersWidget::resetHighFrequencyToNyquist);
    connect(m_sampleRate, &QComboBox::currentIndexChanged, this, &EncoderParametersWidget::sampleRateChanged);
    connect(m_lowFrequency, &QDoubleSpinBox::valueChanged, this, &EncoderParametersWidget::updateFrequencyLimits);
    connect(m_highFrequency, &QDoubleSpinBox::valueChanged, this, &EncoderParametersWidget::updateFrequencyLimits);
    connect(m_performTailoff, &QCheckBox::toggled, this, &EncoderParametersWidget::updateEnabledState);
    connect(m_normalize, &QCheckBox::toggled, this, &EncoderParametersWidget::updateEnabledState);
    connect(m_logMapping, &QCheckBox::toggled, this, &EncoderParametersWidget::updateEnabledState);

    setParameters(EncoderParameters {});
}

EncoderParameters EncoderParametersWidget::parameters() const
{
    EncoderParameters parameters;
    parameters.outputLength = m_outputLength->value();
    parameters.lowFrequency = m_lowFrequency->value();
    parameters.highFrequency = m_highFrequency->value();
    parameters.pixelsPerSecond = static_cast<uint32_t>(m_pixelsPerSecond->value());
    parameters.sampleRate = m_sampleRate->currentData().toUInt();
    parameters.performTailoff = m_performTailoff->isChecked();
    parameters.tailoffFactor = m_tailoffFactor->value();
    parameters.normalize = m_normalize->isChecked();
    parameters.normalizedPeakDb = m_normalizedPeak->value();
    parameters.logMapping = m_logMapping->isChecked();
    parameters.logRangeDb = m_logRange->value();
    parameters.randomPhase = m_randomPhase->isChecked();
    return parameters;
}

void EncoderParametersWidget::setParameters(const EncoderParameters& parameters)
{
    int sampleRateIndex = m_sampleRate->findData(parameters.sampleRate);
    if (sampleRateIndex < 0) {
        m_sampleRate->addItem(tr("%1 kHz").arg(locale().toString(parameters.sampleRate / 1000.0)), parameters.sampleRate);
        sampleRateIndex = m_sampleRate->count() - 1;
    }
    m_sampleRate->setCurrentIndex(sampleRateIndex);

    const double nyquist = parameters.sampleRate / 2.0;
    m_lowFrequency->setRange(0.0, nyquist);
    m_highFrequency->setRange(0.0, nyquist);

    m_outputLength->setValue(parameters.outputLength);
    m_lowFrequency->setValue(parameters.lowFrequency);
    m_highFrequency->setValue(parameters.highFrequency);
    m_pixelsPerSecond->setValue(static_cast<int>(parameters.pixelsPerSecond));
    m_performTailoff->setChecked(parameters.performTailoff);
    m_tailoffFactor->setValue(parameters.tailoffFactor);
    m_normalize->setChecked(parameters.normalize);
    m_normalizedPeak->setValue(parameters.normalizedPeakDb);
    m_logMapping->setChecked(parameters.logMapping);
    m_logRange->setValue(parameters.logRangeDb);
    m_randomPhase->setChecked(parameters.randomPhase);

    updateFrequencyLimits();
    updateEnabledState();
}

void EncoderParametersWidget::updateFrequencyLimits()
{
    const double nyquist = m_sampleRate->currentData().toUInt() / 2.0;

    const QSignalBlocker lowBlocker(m_lowFrequency);
    const QSignalBlocker highBlocker(m_highFrequency);

    m_highFrequency->setRange(m_lowFrequency->value() + 1.0, nyquist);
    m_lowFrequency->setRange(0.0, m_highFrequency->value() - 1.0);
}

void EncoderParametersWidget::resetHighFrequencyToNyquist()
{
    updateFrequencyLimits();
    m_highFrequency->setValue(m_highFrequency->maximum());
}

void EncoderParametersWidget::updateEnabledState()
{
    m_tailoffFactor->setEnabled(m_performTailoff->isChecked());
    m_normalizedPeak->setEnabled(m_normalize->isChecked());
    m_logRange->setEnabled(m_logMapping->isChecked());
}
