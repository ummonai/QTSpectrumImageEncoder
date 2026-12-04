#pragma once

#include <QMainWindow>

class DrawingCanvas;
class EncoderParametersWidget;
class SpectrogramView;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void convert();

private:
    DrawingCanvas* m_canvas = nullptr;
    SpectrogramView* m_spectrogram = nullptr;
    EncoderParametersWidget* m_parameters = nullptr;
};
