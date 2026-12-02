#pragma once

#include <QMainWindow>

class DrawingCanvas;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void convert();

private:
    DrawingCanvas* m_canvas = nullptr;
};
