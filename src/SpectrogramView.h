#pragma once

#include <QImage>
#include <QList>
#include <QRgb>
#include <QWidget>

class SpectrogramView : public QWidget
{
    Q_OBJECT

public:
    explicit SpectrogramView(QWidget* parent = nullptr);

    void setSpectrogram(const QImage& levels);
    void setPlayhead(double fraction);
    void setColorTable(const QList<QRgb>& colorTable);

    QImage image() const { return m_spectrogram; }

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void updateImage();

    QImage m_levels;
    QList<QRgb> m_colorTable;
    QImage m_spectrogram;
    double m_playhead = -1.0;
};
