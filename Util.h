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
} // namespace Util
#endif // UTIL_H
