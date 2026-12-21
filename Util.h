#ifndef UTIL_H
#define UTIL_H

#include <QRgb>
namespace Util {
struct YUV {
    double y;
    double u;
    double v;
};

YUV rgbToYuv(QRgb pixel);

QRgb yuvToRgb(YUV pixel);

} // namespace Util
#endif // UTIL_H
