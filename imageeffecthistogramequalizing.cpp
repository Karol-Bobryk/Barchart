#include "imageeffecthistogramequalizing.h"
#include "Util.h"
#include <QDebug>

ImageEffectHistogramEqualizing::ImageEffectHistogramEqualizing(
    ImageEffect *image_effect)
    : ImageEffectDecorator(
          image_effect,
          static_cast<int>(ImageEffect::EffectType::HISTOGRAM_EQUALIZATION)) {}

ImageEffect *ImageEffectHistogramEqualizing::unlink_type(int type) {
    return ImageEffectDecorator::unlink_type(type);
}

QImage ImageEffectHistogramEqualizing::apply(QImage image) {

    QImage transformed_image = ImageEffectDecorator::apply(image);

    std::array<double, VALUES_SIZE> frequencies =
        calculateYuvFrequencies(transformed_image);

    std::array<double, VALUES_SIZE> lut = {0};

    double sum = 0.0;

    for (int i = 0; i < frequencies.size(); ++i) {
        sum += frequencies[i];
        lut[i] = sum;
    }

    QImage result_image;

    if (image.format() != QImage::Format_RGB32)
        result_image = transformed_image.convertToFormat(QImage::Format_RGB32);
    else
        result_image = transformed_image;

    QRgb *scanline = nullptr;

    for (int y = 0; y < result_image.height(); ++y) {

        scanline = reinterpret_cast<QRgb *>(result_image.scanLine(y));

        for (int x = 0; x < result_image.width(); ++x) {
            QRgb &rgb = scanline[x];
            Util::YUV yuv = Util::rgbToYuv(rgb);

            yuv.y = 255.0 * lut[static_cast<int>(yuv.y)];

            rgb = Util::yuvToRgb(yuv);
        }
    }

    qInfo() << "Applied equalize transform";

    return result_image;
}

std::array<double, VALUES_SIZE>
ImageEffectHistogramEqualizing::calculateYuvFrequencies(const QImage image) {

    auto frequencies = calculateFrequencies(image);

    for (auto &frequency : frequencies)
        frequency /= 100.0;

    return frequencies;
}

std::array<double, VALUES_SIZE>
ImageEffectHistogramEqualizing::calculateFrequencies(const QImage image) {

    std::array<double, VALUES_SIZE> frequencies{};

    if (image.isNull())
        return frequencies;

    QImage rgb_image = image.convertToFormat(QImage::Format_RGB32);

    const size_t pixel_count =
        static_cast<size_t>(rgb_image.width()) * rgb_image.height();

    for (int y = 0; y < rgb_image.height(); ++y) {

        const QRgb *scanline =
            reinterpret_cast<const QRgb *>(rgb_image.constScanLine(y));

        for (int x = 0; x < rgb_image.width(); ++x) {

            const Util::YUV yuv = Util::rgbToYuv(scanline[x]);

            const int luminance = std::clamp(static_cast<int>(yuv.y), 0,
                                             static_cast<int>(VALUES_SIZE - 1));

            ++frequencies[luminance];
        }
    }

    for (auto &frequency : frequencies)
        frequency *= 100.0 / static_cast<double>(pixel_count);

    return frequencies;
}
