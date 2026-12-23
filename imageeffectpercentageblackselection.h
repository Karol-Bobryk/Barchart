#ifndef IMAGEEFFECTPERCENTAGEBLACKSELECTION_H
#define IMAGEEFFECTPERCENTAGEBLACKSELECTION_H
#include "imageeffect.h"

class ImageEffectPercentageBlackSelection : public ImageEffectDecorator {
    double percent;

  public:
    ImageEffectPercentageBlackSelection(ImageEffect *image_effect,
                                        double percent);
    ImageEffect *unlink_type(int type = 0) override;
    QImage apply(QImage image) override;
    static int calculate_threshold(const QImage image, double percent);
    static std::array<int, 256> calculateValueOccurences(const QImage image);
};

#endif // IMAGEEFFECTPERCENTAGEBLACKSELECTION_H
