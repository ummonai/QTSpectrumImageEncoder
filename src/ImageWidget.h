#pragma once

#include "DrawingCanvas.h"

#include <QGroupBox>
#include <QImage>

class QCheckBox;
class QDoubleSpinBox;
class QLabel;
class QPushButton;

class ImageWidget : public QGroupBox
{
    Q_OBJECT

public:
    explicit ImageWidget(QWidget* parent = nullptr);

    ImageSettings settings() const;

public slots:
    void setFittedScale(double scale);

signals:
    void imageChanged(const QImage& image);
    void settingsChanged(const ImageSettings& settings);

private slots:
    void load();
    void remove();
    void updateEnabledState();

private:
    void setFileName(const QString& fileName);

    QPushButton* m_loadButton = nullptr;
    QLabel* m_fileName = nullptr;
    QDoubleSpinBox* m_x = nullptr;
    QDoubleSpinBox* m_y = nullptr;
    QDoubleSpinBox* m_scale = nullptr;
    QDoubleSpinBox* m_exposure = nullptr;
    QCheckBox* m_invert = nullptr;
    QCheckBox* m_fitVertically = nullptr;
    QCheckBox* m_fitHorizontally = nullptr;
    QPushButton* m_removeButton = nullptr;
    bool m_loaded = false;
};
