#pragma once

#include <QGroupBox>

class QSlider;
class QSpinBox;

class DrawingToolsWidget : public QGroupBox
{
    Q_OBJECT

public:
    explicit DrawingToolsWidget(QWidget* parent = nullptr);

    void setPenSize(int size);
    void setPenIntensity(int intensity);

signals:
    void penSizeChanged(int size);
    void penIntensityChanged(int intensity);
    void clearRequested();

private:
    QSlider* m_penSizeSlider = nullptr;
    QSpinBox* m_penSizeSpinBox = nullptr;
    QSlider* m_intensitySlider = nullptr;
    QSpinBox* m_intensitySpinBox = nullptr;
};
