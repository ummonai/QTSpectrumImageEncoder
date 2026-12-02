#pragma once

#include <QImage>
#include <QPoint>
#include <QWidget>

class DrawingCanvas : public QWidget
{
    Q_OBJECT

public:
    explicit DrawingCanvas(QWidget* parent = nullptr);

    QImage image() const;

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    void drawLineTo(const QPoint& point);
    void ensureImageSize(const QSize& size);

    static constexpr int brushSize = 8;
    static constexpr Qt::GlobalColor backgroundColor = Qt::black;
    static constexpr Qt::GlobalColor brushColor = Qt::white;

    QImage m_image;
    QPoint m_lastPoint;
    bool m_drawing = false;
};
