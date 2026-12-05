#include "WaveformView.h"

#include <QPainter>

#include <algorithm>

WaveformView::WaveformView(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_OpaquePaintEvent);
}

void WaveformView::setSamples(const std::vector<int16_t>& samples)
{
    m_samples = samples;
    update();
}

void WaveformView::setPlayhead(double fraction)
{
    if (fraction == m_playhead)
        return;

    m_playhead = fraction;
    update();
}

void WaveformView::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.fillRect(rect(), Qt::black);

    const int w = width();
    const int h = height();
    const double center = (h - 1) / 2.0;

    painter.setPen(QColor(64, 64, 64));
    painter.drawLine(QPointF(0, center), QPointF(w, center));

    if (m_samples.empty() || w <= 0)
        return;

    painter.setPen(palette().color(QPalette::Highlight));

    const double samplesPerPixel = static_cast<double>(m_samples.size()) / w;
    const double scale = center / 32768.0;

    for (int x = 0; x < w; ++x) {
        const size_t begin = static_cast<size_t>(x * samplesPerPixel);
        const size_t end = std::min(m_samples.size(), std::max(begin + 1, static_cast<size_t>((x + 1) * samplesPerPixel)));
        if (begin >= end)
            continue;

        const auto [minimum, maximum] = std::minmax_element(m_samples.begin() + begin, m_samples.begin() + end);
        painter.drawLine(QPointF(x, center - *maximum * scale), QPointF(x, center - *minimum * scale));
    }

    if (m_playhead >= 0.0) {
        const double playheadX = m_playhead * w;
        painter.setPen(Qt::red);
        painter.drawLine(QPointF(playheadX, 0), QPointF(playheadX, h));
    }
}
