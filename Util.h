#ifndef UTIL_H
#define UTIL_H

#include <QImage>
#include <QRgb>

namespace Util {
struct YUV {
    double y;
    double u;
    double v;
};

YUV rgbToYuv(QRgb pixel);

QRgb yuvToRgb(YUV pixel);

QImage getDesiredImageFormat(QImage image, QImage::Format format);

QImage applyGrayscaleLUT(QImage image, std::array<int, 256> lut);

std::array<int, 256> calculateValueOccurencesGrayscale(const QImage image);
} // namespace Util
#endif // UTIL_H
