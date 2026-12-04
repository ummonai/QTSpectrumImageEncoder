#pragma once

#include <QImage>
#include <QPoint>
#include <QWidget>

class QPainter;

struct ImageSettings
{
    double x = 0.0;
    double y = 0.0;
    double scale = 100.0;
    double exposure = 0.0;
    bool invert = false;
    bool fitHorizontally = false;
    bool fitVertically = true;
};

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
    void setBackgroundImage(const QImage& image);
    void setBackgroundSettings(const ImageSettings& settings);

signals:
    void fittedScaleChanged(double scale);

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    void drawLineTo(const QPoint& point);
    void ensureImageSize(const QSize& size);
    void updateBackgroundImage();
    void updateScaledBackground();
    void render(QPainter& painter, const QRect& rect) const;

    static constexpr Qt::GlobalColor backgroundColor = Qt::black;

    QImage m_image;
    QImage m_sourceImage;
    QImage m_backgroundImage;
    QImage m_scaledBackground;
    QPoint m_backgroundPosition;
    ImageSettings m_settings;
    int m_penSize = 8;
    int m_penIntensity = 255;
    QPoint m_lastPoint;
    bool m_drawing = false;
};
