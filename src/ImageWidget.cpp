#include "ImageWidget.h"

#include <QCheckBox>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSignalBlocker>

ImageWidget::ImageWidget(QWidget* parent)
    : QGroupBox(tr("Image"), parent)
{
    const ImageSettings defaults;

    m_loadButton = new QPushButton(tr("Load..."), this);

    m_fileName = new QLabel(this);
    m_fileName->setMinimumWidth(80);
    m_fileName->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    setFileName(QString());

    m_x = new QDoubleSpinBox(this);
    m_x->setRange(0.0, 100.0);
    m_x->setDecimals(1);
    m_x->setSuffix(tr(" %"));
    m_x->setValue(defaults.x);
    m_x->setToolTip(tr("Left edge of the image, in percent of the spectrum length"));

    m_y = new QDoubleSpinBox(this);
    m_y->setRange(0.0, 100.0);
    m_y->setDecimals(1);
    m_y->setSuffix(tr(" %"));
    m_y->setValue(defaults.y);
    m_y->setToolTip(tr("Bottom edge of the image, in percent of the frequency range"));

    m_scale = new QDoubleSpinBox(this);
    m_scale->setRange(0.1, 10000.0);
    m_scale->setDecimals(1);
    m_scale->setSingleStep(5.0);
    m_scale->setSuffix(tr(" %"));
    m_scale->setValue(defaults.scale);
    m_scale->setToolTip(tr("Image size in percent of the original image"));

    m_exposure = new QDoubleSpinBox(this);
    m_exposure->setRange(-6.0, 6.0);
    m_exposure->setDecimals(1);
    m_exposure->setSingleStep(0.1);
    m_exposure->setSuffix(tr(" EV"));
    m_exposure->setValue(defaults.exposure);
    m_exposure->setToolTip(tr("Brightness change in stops: +1 EV doubles, -1 EV halves the intensity"));

    m_invert = new QCheckBox(tr("Invert"), this);
    m_invert->setChecked(defaults.invert);

    m_fitVertically = new QCheckBox(tr("Fit vertically"), this);
    m_fitVertically->setChecked(defaults.fitVertically);

    m_fitHorizontally = new QCheckBox(tr("Fit horizontally"), this);
    m_fitHorizontally->setChecked(defaults.fitHorizontally);

    m_removeButton = new QPushButton(tr("Remove"), this);

    auto* xLabel = new QLabel(tr("X"), this);
    xLabel->setBuddy(m_x);

    auto* yLabel = new QLabel(tr("Y"), this);
    yLabel->setBuddy(m_y);

    auto* scaleLabel = new QLabel(tr("Scale"), this);
    scaleLabel->setBuddy(m_scale);

    auto* exposureLabel = new QLabel(tr("Exposure"), this);
    exposureLabel->setBuddy(m_exposure);

    auto* layout = new QHBoxLayout(this);
    layout->addWidget(m_loadButton);
    layout->addWidget(m_fileName, 1);
    layout->addSpacing(8);
    layout->addWidget(xLabel);
    layout->addWidget(m_x);
    layout->addSpacing(8);
    layout->addWidget(yLabel);
    layout->addWidget(m_y);
    layout->addSpacing(8);
    layout->addWidget(scaleLabel);
    layout->addWidget(m_scale);
    layout->addSpacing(8);
    layout->addWidget(exposureLabel);
    layout->addWidget(m_exposure);
    layout->addSpacing(8);
    layout->addWidget(m_invert);
    layout->addWidget(m_fitVertically);
    layout->addWidget(m_fitHorizontally);
    layout->addSpacing(8);
    layout->addWidget(m_removeButton);

    connect(m_loadButton, &QPushButton::clicked, this, &ImageWidget::load);
    connect(m_removeButton, &QPushButton::clicked, this, &ImageWidget::remove);

    const auto emitSettings = [this] { emit settingsChanged(settings()); };
    for (QDoubleSpinBox* spinBox : { m_x, m_y, m_scale, m_exposure })
        connect(spinBox, &QDoubleSpinBox::valueChanged, this, emitSettings);
    connect(m_fitVertically, &QCheckBox::toggled, this, &ImageWidget::updateEnabledState);
    connect(m_fitHorizontally, &QCheckBox::toggled, this, &ImageWidget::updateEnabledState);
    for (QCheckBox* checkBox : { m_invert, m_fitVertically, m_fitHorizontally })
        connect(checkBox, &QCheckBox::toggled, this, emitSettings);

    updateEnabledState();
}

ImageSettings ImageWidget::settings() const
{
    ImageSettings settings;
    settings.x = m_x->value();
    settings.y = m_y->value();
    settings.scale = m_scale->value();
    settings.exposure = m_exposure->value();
    settings.invert = m_invert->isChecked();
    settings.fitHorizontally = m_fitHorizontally->isChecked();
    settings.fitVertically = m_fitVertically->isChecked();
    return settings;
}

void ImageWidget::load()
{
    const QString path = QFileDialog::getOpenFileName(this, tr("Load image"), QString(), tr("Images (*.png *.jpg *.jpeg *.bmp)"));
    if (path.isEmpty())
        return;

    const QImage image(path);
    if (image.isNull()) {
        QMessageBox::warning(this, tr("Load image"), tr("Could not read %1").arg(path));
        return;
    }

    m_loaded = true;
    setFileName(QFileInfo(path).fileName());
    updateEnabledState();
    emit imageChanged(image);
}

void ImageWidget::remove()
{
    m_loaded = false;
    setFileName(QString());
    updateEnabledState();
    emit imageChanged(QImage());
}

void ImageWidget::updateEnabledState()
{
    m_x->setEnabled(m_loaded);
    m_y->setEnabled(m_loaded);
    const bool fitted = m_fitVertically->isChecked() || m_fitHorizontally->isChecked();
    const bool stretched = m_fitVertically->isChecked() && m_fitHorizontally->isChecked();
    m_scale->setEnabled(m_loaded && !fitted);
    m_scale->setSpecialValueText(stretched ? tr("Stretched") : QString());
    if (stretched) {
        const QSignalBlocker blocker(m_scale);
        m_scale->setValue(m_scale->minimum());
    }
    m_exposure->setEnabled(m_loaded);
    m_invert->setEnabled(m_loaded);
    m_fitVertically->setEnabled(m_loaded);
    m_fitHorizontally->setEnabled(m_loaded);
    m_removeButton->setEnabled(m_loaded);
}

void ImageWidget::setFittedScale(double scale)
{
    const QSignalBlocker blocker(m_scale);
    m_scale->setValue(scale);
}

void ImageWidget::setFileName(const QString& fileName)
{
    m_fileName->setText(fileName.isEmpty() ? tr("No image") : fileName);
    m_fileName->setToolTip(fileName);
}
