#ifndef UTIL_H
#define UTIL_H

#include <QRgb>
namespace Util {
struct YUV {
    double y;
    double u;
    double v;
};

YUV rgbToYuv(QRgb pixel) {

    double r = qRed(pixel);
    double g = qGreen(pixel);
    double b = qBlue(pixel);

    YUV result;

    result.y = 0.299 * r + 0.587 * g + 0.114 * b;

    result.u = -0.14713 * r - 0.28886 * g + 0.436 * b;

    result.v = 0.615 * r - 0.51499 * g - 0.10001 * b;

    return result;
}

QRgb yuvToRgb(YUV pixel) {

    int r = qRound(pixel.y + 1.13983 * pixel.v);

    int g = qRound(pixel.y - 0.39465 * pixel.u - 0.58060 * pixel.v);

    int b = qRound(pixel.y + 2.03211 * pixel.u);

    return qRgb(std::clamp(r, 0, 255), std::clamp(g, 0, 255),
                std::clamp(b, 0, 255));
}

} // namespace Util
#endif // UTIL_H
