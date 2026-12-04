#include "ColorMaps.h"

#include <QObject>

#include <algorithm>
#include <cmath>

const std::vector<ColorMap>& colorMaps()
{
    static const std::vector<ColorMap> maps = {
        { QObject::tr("Grayscale"), { QColor(0, 0, 0), QColor(255, 255, 255) } },
        { QObject::tr("Green"), { QColor(0, 0, 0), QColor(0, 14, 7), QColor(0, 28, 15), QColor(0, 45, 23), QColor(0, 76, 38), QColor(0, 104, 52), QColor(0, 136, 68), QColor(0, 171, 85), QColor(3, 206, 104), QColor(0, 228, 116), QColor(0, 240, 125), QColor(0, 252, 134), QColor(55, 255, 155), QColor(118, 255, 178), QColor(176, 255, 199), QColor(180, 255, 200) } },
        { QObject::tr("Viridis"), { QColor(68, 1, 84), QColor(65, 22, 98), QColor(63, 45, 114), QColor(60, 70, 131), QColor(55, 90, 139), QColor(48, 108, 139), QColor(41, 126, 140), QColor(34, 143, 140), QColor(53, 162, 129), QColor(68, 177, 116), QColor(85, 193, 104), QColor(115, 205, 90), QColor(160, 213, 72), QColor(209, 223, 54), QColor(250, 231, 38), QColor(253, 231, 37) } },
        { QObject::tr("Inferno"), { QColor(0, 0, 4), QColor(18, 5, 40), QColor(38, 11, 80), QColor(70, 16, 97), QColor(100, 21, 109), QColor(128, 31, 105), QColor(157, 41, 99), QColor(183, 56, 84), QColor(212, 75, 67), QColor(228, 98, 44), QColor(244, 125, 25), QColor(248, 154, 57), QColor(252, 184, 95), QColor(252, 220, 145), QColor(252, 251, 188), QColor(252, 253, 191) } },
        { QObject::tr("Heat"), { QColor(0, 0, 0), QColor(21, 0, 0), QColor(43, 0, 0), QColor(68, 1, 0), QColor(114, 5, 0), QColor(157, 8, 0), QColor(192, 21, 0), QColor(218, 46, 0), QColor(245, 72, 3), QColor(255, 105, 0), QColor(255, 148, 0), QColor(255, 190, 0), QColor(255, 217, 30), QColor(255, 236, 66), QColor(255, 254, 98), QColor(255, 255, 100) } },
        { QObject::tr("Blue"), { QColor(0, 0, 0), QColor(0, 0, 29), QColor(0, 0, 57), QColor(0, 3, 85), QColor(0, 18, 116), QColor(0, 32, 144), QColor(0, 52, 169), QColor(0, 80, 191), QColor(3, 110, 212), QColor(0, 136, 228), QColor(0, 165, 240), QColor(0, 193, 252), QColor(37, 212, 255), QColor(78, 226, 255), QColor(118, 239, 255), QColor(120, 240, 255) } },
        { QObject::tr("Plasma"), { QColor(13, 8, 135), QColor(45, 5, 148), QColor(80, 2, 161), QColor(111, 6, 164), QColor(138, 10, 165), QColor(161, 29, 152), QColor(184, 49, 137), QColor(201, 69, 122), QColor(219, 94, 106), QColor(232, 114, 89), QColor(243, 136, 73), QColor(249, 161, 59), QColor(253, 187, 44), QColor(247, 219, 38), QColor(240, 247, 33), QColor(240, 249, 33) } },
    };
    return maps;
}

QList<QRgb> colorTable(const ColorMap& colorMap)
{
    QList<QRgb> table(256);
    const auto& stops = colorMap.stops;
    const int segments = static_cast<int>(stops.size()) - 1;

    for (int i = 0; i < 256; ++i) {
        const double position = i / 255.0 * segments;
        const int index = std::min(static_cast<int>(position), segments - 1);
        const double fraction = position - index;
        const QColor& a = stops[index];
        const QColor& b = stops[index + 1];
        auto mix = [fraction](int from, int to) {
            return static_cast<int>(std::lround(from + (to - from) * fraction));
        };
        table[i] = qRgb(mix(a.red(), b.red()), mix(a.green(), b.green()), mix(a.blue(), b.blue()));
    }

    return table;
}
