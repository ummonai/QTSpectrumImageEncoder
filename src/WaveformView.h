#pragma once

#include <QWidget>

#include <cstdint>
#include <vector>

class WaveformView : public QWidget
{
    Q_OBJECT

public:
    explicit WaveformView(QWidget* parent = nullptr);

    void setSamples(const std::vector<int16_t>& samples);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    std::vector<int16_t> m_samples;
};
