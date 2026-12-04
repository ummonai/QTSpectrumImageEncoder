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

    int penSize() const { return m_penSize; }
    int penIntensity() const { return m_penIntensity; }

public slots:
    void setPenSize(int size);
    void setPenIntensity(int intensity);
    void clear();

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    void drawLineTo(const QPoint& point);
    void ensureImageSize(const QSize& size);

    static constexpr Qt::GlobalColor backgroundColor = Qt::black;

    QImage m_image;
    int m_penSize = 8;
    int m_penIntensity = 255;
    QPoint m_lastPoint;
    bool m_drawing = false;
};
