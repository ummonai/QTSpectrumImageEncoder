#pragma once

#include "Spectrogram.h"

#include <QGroupBox>

class QComboBox;
class QLineEdit;

class SpectrogramSettingsWidget : public QGroupBox
{
    Q_OBJECT

public:
    explicit SpectrogramSettingsWidget(QWidget* parent = nullptr);

    int fftSize() const;
    WindowFunction windowFunction() const;
    int colorMapIndex() const;

    void setPixelsPerSecond(double pixelsPerSecond);

signals:
    void fftSizeChanged(int fftSize);
    void windowFunctionChanged();
    void colorMapChanged(int index);

private:
    QComboBox* m_fftSize = nullptr;
    QComboBox* m_window = nullptr;
    QLineEdit* m_pixelsPerSecond = nullptr;
    QComboBox* m_colorMap = nullptr;
};
