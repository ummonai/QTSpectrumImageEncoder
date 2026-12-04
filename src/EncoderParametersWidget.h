#pragma once

#include "SpectrumEncoder.h"

#include <QGroupBox>

class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QSpinBox;

class EncoderParametersWidget : public QGroupBox
{
    Q_OBJECT

public:
    explicit EncoderParametersWidget(QWidget* parent = nullptr);

    EncoderParameters parameters() const;
    void setParameters(const EncoderParameters& parameters);

signals:
    void sampleRateChanged();

private:
    void updateFrequencyLimits();
    void resetHighFrequencyToNyquist();
    void updateEnabledState();

    QDoubleSpinBox* m_outputLength = nullptr;
    QDoubleSpinBox* m_lowFrequency = nullptr;
    QDoubleSpinBox* m_highFrequency = nullptr;
    QSpinBox* m_pixelsPerSecond = nullptr;
    QComboBox* m_sampleRate = nullptr;
    QCheckBox* m_performTailoff = nullptr;
    QDoubleSpinBox* m_tailoffFactor = nullptr;
    QCheckBox* m_normalize = nullptr;
    QDoubleSpinBox* m_normalizedPeak = nullptr;
    QCheckBox* m_logMapping = nullptr;
    QDoubleSpinBox* m_logRange = nullptr;
    QCheckBox* m_randomPhase = nullptr;
};
