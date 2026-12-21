#ifndef IMAGEEFFECTHISTOGRAMEQUALIZING_H
#define IMAGEEFFECTHISTOGRAMEQUALIZING_H

#include "imageeffect.h"

constexpr size_t VALUES_SIZE = 256;

class ImageEffectHistogramEqualizing : public ImageEffectDecorator {

  public:
    ImageEffectHistogramEqualizing(ImageEffect *image_effect);

    ImageEffect *unlink_type(int type = 0) override;
    QImage apply(QImage image) override;

  private:
    std::array<double, VALUES_SIZE> calculateFrequencies(const QImage image);
    std::array<double, VALUES_SIZE> calculateYuvFrequencies(const QImage image);
};

#endif // IMAGEEFFECTHISTOGRAMEQUALIZING_H
