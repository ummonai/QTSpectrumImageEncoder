#include "SpectrogramView.h"

#include <QPainter>

#include <algorithm>

SpectrogramView::SpectrogramView(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_OpaquePaintEvent);
}

void SpectrogramView::setSpectrogram(const QImage& levels)
{
    m_levels = levels;
    updateImage();
}

void SpectrogramView::setColorTable(const QList<QRgb>& colorTable)
{
    m_colorTable = colorTable;
    updateImage();
}

void SpectrogramView::updateImage()
{
    if (m_levels.isNull() || m_colorTable.isEmpty()) {
        m_spectrogram = QImage();
        update();
        return;
    }

    const QImage levels = m_levels.convertToFormat(QImage::Format_Grayscale8);
    QImage indexed(levels.size(), QImage::Format_Indexed8);
    indexed.setColorTable(m_colorTable);
    for (int y = 0; y < levels.height(); ++y)
        std::copy_n(levels.constScanLine(y), levels.width(), indexed.scanLine(y));

    m_spectrogram = indexed.convertToFormat(QImage::Format_RGB32);
    update();
}

void SpectrogramView::setPlayhead(double fraction)
{
    if (fraction == m_playhead)
        return;

    m_playhead = fraction;
    update();
}

void SpectrogramView::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.fillRect(rect(), m_colorTable.isEmpty() ? QColor(Qt::black) : QColor(m_colorTable.front()));

    if (m_spectrogram.isNull())
        return;

    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.drawImage(rect(), m_spectrogram);

    if (m_playhead >= 0.0) {
        const double x = m_playhead * width();
        painter.setPen(Qt::red);
        painter.drawLine(QPointF(x, 0), QPointF(x, height()));
    }
}
