#include "DrawingCanvas.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPaintEvent>
#include <QResizeEvent>

DrawingCanvas::DrawingCanvas(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StaticContents);
    setCursor(Qt::CrossCursor);
}

QImage DrawingCanvas::image() const
{
    return m_image.copy(rect());
}

void DrawingCanvas::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    painter.drawImage(event->rect(), m_image, event->rect());
}

void DrawingCanvas::resizeEvent(QResizeEvent* event)
{
    ensureImageSize(event->size());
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
    painter.setPen(QPen(brushColor, brushSize, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawLine(m_lastPoint, point);

    const int radius = brushSize / 2 + 2;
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
