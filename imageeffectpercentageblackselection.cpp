#include "imageeffectpercentageblackselection.h"
#include "Util.h"
#include <QDebug>

ImageEffectPercentageBlackSelection::ImageEffectPercentageBlackSelection(
    ImageEffect *image_effect, double percent)
    : ImageEffectDecorator(
          image_effect,
          static_cast<int>(ImageEffect::EffectType::PERCENT_BLACK)),
      percent(percent) {}

ImageEffect *ImageEffectPercentageBlackSelection::unlink_type(int type) {
    return ImageEffectDecorator::unlink_type(type);
}

QImage ImageEffectPercentageBlackSelection::apply(QImage image) {

    QImage transformed_image = ImageEffectDecorator::apply(image);

    QImage result_image = Util::getDesiredImageFormat(
        transformed_image, QImage::Format_Grayscale8);

    std::array<int, 256> lut = {0};

    int threshold = calculate_threshold(result_image, percent);

    for (int i = 0; i < lut.size(); ++i) {
        lut[i] = (i >= threshold) * 255;
    }

    result_image = Util::applyGrayscaleLUT(result_image, lut);

    result_image.convertTo(QImage::Format_RGB32);

    qInfo() << "Applied binarization";

    return result_image;
}

int ImageEffectPercentageBlackSelection::calculate_threshold(const QImage image,
                                                             double percent) {
    std::array<int, 256> frequencies = calculateValueOccurences(image);

    const size_t pixel_count = image.height() * image.width();

    const size_t pixels_below_threshold = pixel_count * (percent / 100.0);

    int threshold = 0;
    int sum_of_pixels = 0;

    for (int i = 0; i < frequencies.size(); ++i) {

        sum_of_pixels += frequencies[i];

        if (sum_of_pixels <= pixels_below_threshold)
            threshold = i;
        else
            break;
    }

    return threshold;
}

std::array<int, 256>
ImageEffectPercentageBlackSelection::calculateValueOccurences(
    const QImage image) {

    std::array<int, 256> values = {0};

    if (image.isNull())
        return values;

    QImage rgb_image;
    constexpr QImage::Format desired_format = QImage::Format_Grayscale8;

    if (rgb_image.format() != desired_format)
        rgb_image = image.convertToFormat(desired_format);
    else
        rgb_image = image;

    const size_t pixel_count = rgb_image.width() * rgb_image.height();

    for (int y = 0; y < rgb_image.height(); ++y) {

        const uchar *scanline = rgb_image.constScanLine(y);
        for (int x = 0; x < rgb_image.width(); ++x)
            ++values[scanline[x]];
    }

    return values;
}
