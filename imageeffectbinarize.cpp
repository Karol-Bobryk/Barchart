#include "imageeffectbinarize.h"
#include <QDebug>

ImageEffectBinarize::ImageEffectBinarize(ImageEffect *image_effect,
                                         int threshold)
    : ImageEffectDecorator(
          image_effect,
          static_cast<int>(ImageEffect::EffectType::BINARIZATION)),
      threshold(threshold) {}

ImageEffect *ImageEffectBinarize::unlink_type(int type) {
    return ImageEffectDecorator::unlink_type(type);
}

QImage ImageEffectBinarize::apply(QImage image) {

    QImage transformed_image = ImageEffectDecorator::apply(image);

    std::array<int, 256> lut = {0};

    for (int i = 0; i < lut.size(); ++i) {
        lut[i] = (i >= threshold) * 255;
    }

    QImage result_image;

    constexpr QImage::Format desired_format = QImage::Format_Grayscale8;

    if (transformed_image.format() != desired_format)
        result_image = transformed_image.convertToFormat(desired_format);
    else
        result_image = transformed_image;

    uchar *scanline = nullptr;

    for (int y = 0; y < result_image.height(); ++y) {

        scanline = result_image.scanLine(y);

        for (int x = 0; x < result_image.width(); ++x) {
            uchar &pixel = scanline[x];
            pixel = lut[pixel];
        }
    }

    result_image.convertTo(QImage::Format_RGB32);

    qInfo() << "Applied binarization";

    return result_image;
}
