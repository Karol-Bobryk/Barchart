#include "Util.h"

Util::YUV Util::rgbToYuv(QRgb pixel) {
    double r = qRed(pixel);
    double g = qGreen(pixel);
    double b = qBlue(pixel);

    YUV result;

    result.y = 0.299 * r + 0.587 * g + 0.114 * b;

    result.u = -0.14713 * r - 0.28886 * g + 0.436 * b;

    result.v = 0.615 * r - 0.51499 * g - 0.10001 * b;

    return result;
}

QRgb Util::yuvToRgb(Util::YUV pixel) {
    int r = qRound(pixel.y + 1.13983 * pixel.v);

    int g = qRound(pixel.y - 0.39465 * pixel.u - 0.58060 * pixel.v);

    int b = qRound(pixel.y + 2.03211 * pixel.u);

    return qRgb(std::clamp(r, 0, 255), std::clamp(g, 0, 255),
                std::clamp(b, 0, 255));
}

QImage Util::getDesiredImageFormat(QImage image, QImage::Format format) {
    return (image.format() != format) ? image.convertToFormat(format) : image;
}

QImage Util::applyGrayscaleLUT(QImage image, std::array<int, 256> lut) {
    uchar *scanline = nullptr;

    for (int y = 0; y < image.height(); ++y) {
        scanline = image.scanLine(y);
        for (int x = 0; x < image.width(); ++x) {
            uchar &pixel = scanline[x];
            pixel = lut[pixel];
        }
    }

    return image;
}

std::array<int, 256>
Util::calculateValueOccurencesGrayscale(const QImage image) {

    std::array<int, 256> values = {0};

    if (image.isNull())
        return values;

    QImage rgb_image =
        Util::getDesiredImageFormat(image, QImage::Format::Format_Grayscale8);

    for (int y = 0; y < rgb_image.height(); ++y) {

        const uchar *scanline = rgb_image.constScanLine(y);
        for (int x = 0; x < rgb_image.width(); ++x)
            ++values[scanline[x]];
    }

    return values;
}
