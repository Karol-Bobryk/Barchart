#ifndef IMAGEEFFECTBINARIZE_H
#define IMAGEEFFECTBINARIZE_H

#include "imageeffect.h"
#include <QObject>

class ImageEffectBinarize : public ImageEffectDecorator {
    int threshold = 0;

  public:
    ImageEffectBinarize(ImageEffect *image_effect, int threshold);
    ImageEffect *unlink_type(int type = 0) override;
    QImage apply(QImage image) override;
};

#endif // IMAGEEFFECTBINARIZE_H
