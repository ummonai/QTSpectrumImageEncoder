#pragma once

#include <QColor>
#include <QList>
#include <QRgb>
#include <QString>

#include <vector>

struct ColorMap
{
    QString name;
    std::vector<QColor> stops;
};

const std::vector<ColorMap>& colorMaps();

QList<QRgb> colorTable(const ColorMap& colorMap);
