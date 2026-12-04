#pragma once

#include <QImage>
#include <QWidget>

class SpectrogramView : public QWidget
{
    Q_OBJECT

public:
    explicit SpectrogramView(QWidget* parent = nullptr);

    void setSpectrogram(const QImage& spectrogram);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QImage m_spectrogram;
};
