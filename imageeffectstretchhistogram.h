#ifndef IMAGEEFFECTSTRETCHHISTOGRAM_H
#define IMAGEEFFECTSTRETCHHISTOGRAM_H

#include "imageeffect.h"
#include <QImage>

class ImageEffectStretchHistogram : public ImageEffectDecorator {
  public:
    ImageEffectStretchHistogram(ImageEffect *image_effect, double min,
                                double max);

    QImage apply(QImage image) override;

  private:
    double min = 0;
    double max = 0;
    ImageEffect *unlink_type(int type = 0) override;

    QImage contrastStretching(QImage image, double min, double max);
};

#endif // IMAGEEFFECTSTRETCHHISTOGRAM_H
