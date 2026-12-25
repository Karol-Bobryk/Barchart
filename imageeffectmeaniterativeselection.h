#ifndef IMAGEEFFECTMEANITERATIVESELECTION_H
#define IMAGEEFFECTMEANITERATIVESELECTION_H

#include "imageeffect.h"

class ImageEffectMeanIterativeSelection : public ImageEffectDecorator {
    int calculate_threshold(const std::array<int, 256> histogram);

  public:
    ImageEffectMeanIterativeSelection(ImageEffect *image_effect);
    QImage apply(QImage image) override;
    ImageEffect *unlink_type(int type) override;
};

#endif // IMAGEEFFECTMEANITERATIVESELECTION_H
