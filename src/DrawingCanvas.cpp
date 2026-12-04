#include "DrawingCanvas.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPaintEvent>
#include <QResizeEvent>

#include <algorithm>
#include <cmath>

DrawingCanvas::DrawingCanvas(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StaticContents);
    setCursor(Qt::CrossCursor);
}

QImage DrawingCanvas::image() const
{
    QImage result(size(), QImage::Format_RGB32);
    QPainter painter(&result);
    render(painter, rect());
    return result;
}

void DrawingCanvas::setBackgroundImage(const QImage& image)
{
    m_sourceImage = image;
    updateBackgroundImage();
}

void DrawingCanvas::setBackgroundSettings(const ImageSettings& settings)
{
    const bool invertChanged = settings.invert != m_settings.invert;
    m_settings = settings;
    if (invertChanged)
        updateBackgroundImage();
    else
        updateScaledBackground();
}

void DrawingCanvas::updateBackgroundImage()
{
    if (m_sourceImage.isNull()) {
        m_backgroundImage = QImage();
    } else {
        QImage source = m_sourceImage.convertToFormat(QImage::Format_ARGB32);
        if (m_settings.invert)
            source.invertPixels(QImage::InvertRgb);

        QImage flattened(source.size(), QImage::Format_RGB32);
        flattened.fill(backgroundColor);
        QPainter painter(&flattened);
        painter.drawImage(QPoint(0, 0), source);
        painter.end();
        m_backgroundImage = flattened.convertToFormat(QImage::Format_Grayscale8);
    }
    updateScaledBackground();
}

void DrawingCanvas::updateScaledBackground()
{
    m_scaledBackground = QImage();

    if (!m_backgroundImage.isNull() && width() > 0 && height() > 0) {
        const QSizeF source = m_backgroundImage.size();
        double horizontalFactor = m_settings.scale / 100.0;
        double verticalFactor = horizontalFactor;
        if (m_settings.fitHorizontally && m_settings.fitVertically) {
            horizontalFactor = width() / source.width();
            verticalFactor = height() / source.height();
        } else if (m_settings.fitHorizontally) {
            horizontalFactor = verticalFactor = width() / source.width();
        } else if (m_settings.fitVertically) {
            horizontalFactor = verticalFactor = height() / source.height();
        }

        if (m_settings.fitHorizontally != m_settings.fitVertically)
            emit fittedScaleChanged(horizontalFactor * 100.0);

        const QSize target(std::max(1, static_cast<int>(std::lround(source.width() * horizontalFactor))),
                           std::max(1, static_cast<int>(std::lround(source.height() * verticalFactor))));

        m_scaledBackground = target == m_backgroundImage.size()
            ? m_backgroundImage.copy()
            : m_backgroundImage.scaled(target, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

        if (m_settings.exposure != 0.0) {
            const double gain = std::exp2(m_settings.exposure);
            uchar table[256];
            for (int level = 0; level < 256; ++level)
                table[level] = static_cast<uchar>(std::clamp(std::lround(level * gain), 0L, 255L));
            for (int y = 0; y < m_scaledBackground.height(); ++y) {
                uchar* line = m_scaledBackground.scanLine(y);
                for (int x = 0; x < m_scaledBackground.width(); ++x)
                    line[x] = table[line[x]];
            }
        }

        const int left = static_cast<int>(std::lround(m_settings.x / 100.0 * width()));
        const int bottom = height() - static_cast<int>(std::lround(m_settings.y / 100.0 * height()));
        m_backgroundPosition = QPoint(left, bottom - target.height());
    }

    update();
}

void DrawingCanvas::render(QPainter& painter, const QRect& rect) const
{
    painter.fillRect(rect, backgroundColor);
    if (!m_scaledBackground.isNull())
        painter.drawImage(m_backgroundPosition, m_scaledBackground);
    painter.setCompositionMode(QPainter::CompositionMode_Lighten);
    painter.drawImage(rect, m_image, rect);
}

void DrawingCanvas::setPenSize(int size)
{
    m_penSize = std::max(1, size);
}

void DrawingCanvas::setPenIntensity(int intensity)
{
    m_penIntensity = std::clamp(intensity, 0, 255);
}

void DrawingCanvas::clear()
{
    m_image.fill(backgroundColor);
    update();
}

void DrawingCanvas::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    painter.setClipRect(event->rect());
    render(painter, event->rect());
}

void DrawingCanvas::resizeEvent(QResizeEvent* event)
{
    ensureImageSize(event->size());
    updateScaledBackground();
    QWidget::resizeEvent(event);
}

void DrawingCanvas::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton)
        return;

    m_lastPoint = event->position().toPoint();
    m_drawing = true;
    drawLineTo(m_lastPoint);
}

void DrawingCanvas::mouseMoveEvent(QMouseEvent* event)
{
    if (m_drawing && (event->buttons() & Qt::LeftButton))
        drawLineTo(event->position().toPoint());
}

void DrawingCanvas::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && m_drawing) {
        drawLineTo(event->position().toPoint());
        m_drawing = false;
    }
}

void DrawingCanvas::drawLineTo(const QPoint& point)
{
    QPainter painter(&m_image);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(QColor(m_penIntensity, m_penIntensity, m_penIntensity), m_penSize, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawLine(m_lastPoint, point);

    const int radius = m_penSize / 2 + 2;
    update(QRect(m_lastPoint, point).normalized().adjusted(-radius, -radius, radius, radius));
    m_lastPoint = point;
}

void DrawingCanvas::ensureImageSize(const QSize& size)
{
    if (m_image.width() >= size.width() && m_image.height() >= size.height())
        return;

    QImage newImage(size.expandedTo(m_image.size()), QImage::Format_RGB32);
    newImage.fill(backgroundColor);

    QPainter painter(&newImage);
    painter.drawImage(QPoint(0, 0), m_image);
    m_image = std::move(newImage);
}
