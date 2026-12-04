#include "SpectrogramView.h"

#include <QPainter>

SpectrogramView::SpectrogramView(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_OpaquePaintEvent);
}

void SpectrogramView::setSpectrogram(const QImage& spectrogram)
{
    m_spectrogram = spectrogram;
    update();
}

void SpectrogramView::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.fillRect(rect(), Qt::black);

    if (m_spectrogram.isNull())
        return;

    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.drawImage(rect(), m_spectrogram);
}
