#include "imageeffectstretchhistogram.h"
#include "Util.h"
#include <QDebug>
#include <QMessageBox>

ImageEffectStretchHistogram::ImageEffectStretchHistogram(
    ImageEffect *image_effect, double min, double max)
    : ImageEffectDecorator(
          image_effect,
          static_cast<int>(ImageEffect::EffectType::HISTOGRAM_STRETCHING)),
      min(min), max(max) {}

QImage ImageEffectStretchHistogram::apply(QImage image) {
    QImage transformed_image = ImageEffectDecorator::apply(image);

    transformed_image = contrastStretching(transformed_image, min, max);

    qInfo() << "Applied stretch transform";

    return transformed_image;
}

ImageEffect *ImageEffectStretchHistogram::unlink_type(int type) {

    return ImageEffectDecorator::unlink_type(type);
}

QImage ImageEffectStretchHistogram::contrastStretching(QImage image, double min,
                                                       double max) {
    if (image.isNull()) {
        qInfo() << "Cannot stretch a null image";
        QMessageBox::warning(nullptr, "Image conversion failure",
                             "Cannot operate on null images");
        throw std::runtime_error(
            "Cannot perform contrast stretch on a null image");
    }

    QImage result_image;

    if (image.format() != QImage::Format_RGB32)
        result_image = image.convertToFormat(QImage::Format_RGB32);
    else
        result_image = image; // Don't create a copy!!

    if (max <= min) {
        return result_image;
    }

    for (int y = 0; y < result_image.height(); ++y) {
        QRgb *line = reinterpret_cast<QRgb *>(result_image.scanLine(y));

        for (int x = 0; x < result_image.width(); ++x) {
            Util::YUV yuv = Util::rgbToYuv(line[x]);
            QRgb &rgb = line[x];

            yuv.y = std::clamp(255.0 * (yuv.y - min) / (double)(max - min), 0.0,
                               255.0);

            rgb = Util::yuvToRgb(yuv);
        }
    }

    return result_image;
}
