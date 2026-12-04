#pragma once

#include "Spectrogram.h"

#include <QGroupBox>

class QComboBox;
class QLineEdit;
class QPushButton;

class SpectrogramSettingsWidget : public QGroupBox
{
    Q_OBJECT

public:
    explicit SpectrogramSettingsWidget(QWidget* parent = nullptr);

    int fftSize() const;
    WindowFunction windowFunction() const;
    int colorMapIndex() const;

    void setPixelsPerSecond(double pixelsPerSecond);
    void setExportEnabled(bool enabled);

signals:
    void fftSizeChanged(int fftSize);
    void windowFunctionChanged();
    void colorMapChanged(int index);
    void exportPngRequested();

private:
    QComboBox* m_fftSize = nullptr;
    QComboBox* m_window = nullptr;
    QLineEdit* m_pixelsPerSecond = nullptr;
    QPushButton* m_exportPng = nullptr;
    QComboBox* m_colorMap = nullptr;
};
