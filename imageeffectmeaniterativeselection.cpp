#include "imageeffectmeaniterativeselection.h"
#include "Util.h"
#include <QDebug>

ImageEffectMeanIterativeSelection::ImageEffectMeanIterativeSelection(
    ImageEffect *image_effect)
    : ImageEffectDecorator(
          image_effect,
          static_cast<int>(ImageEffect::EffectType::MEAN_ITERATIVE)) {}

QImage ImageEffectMeanIterativeSelection::apply(QImage image) {
    QImage transformed_image = ImageEffectDecorator::apply(image);

    QImage result_image = Util::getDesiredImageFormat(
        transformed_image, QImage::Format::Format_Grayscale8);

    auto histogram = Util::calculateValueOccurencesGrayscale(result_image);

    int threshold = calculate_threshold(histogram);
    qInfo() << "threshold: " << threshold;

    std::array<int, 256> lut = {0};

    std::fill(lut.begin() + threshold, lut.end(), 255);
    qInfo() << "lut: " << lut;

    result_image = Util::applyGrayscaleLUT(result_image, lut);

    result_image.convertTo(QImage::Format::Format_RGB32);

    return result_image;
}

ImageEffect *ImageEffectMeanIterativeSelection::unlink_type(int type) {
    return ImageEffectDecorator::unlink_type(type);
}

int ImageEffectMeanIterativeSelection::calculate_threshold(
    const std::array<int, 256> histogram) {

    int mean_low = 128;
    int mean_high = 128;

    int threshold = histogram.size() / 2;
    int threshold_previous = -1;

    do {
        int sum = 0;
        int denominator = 0;

        for (int i = 0; i < threshold; ++i) {
            sum += i * histogram[i];
            denominator += histogram[i];
        }

        mean_low = sum / ((denominator != 0) ? denominator : 1);

        sum = 0;
        denominator = 0;

        for (int i = threshold; i < histogram.size(); ++i) {
            sum += i * histogram[i];
            denominator += histogram[i];
        }

        mean_high = sum / ((denominator != 0) ? denominator : 1);

        threshold_previous = threshold;
        threshold = (mean_low + mean_high) / 2;

    } while (mean_low != mean_high && threshold != threshold_previous);

    return threshold;
}
