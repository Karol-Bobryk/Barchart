#ifndef IMAGEEFFECT_H
#define IMAGEEFFECT_H

#include <QImage>
#include <QObject>

class ImageEffect {
  protected:
    int type = 0;

  public:
    virtual ~ImageEffect() {}

    virtual ImageEffect *unlink_type(int type = 0) = 0;
    virtual QImage apply(const QImage image) = 0;
    virtual int getType();

    enum class EffectType : int {
        NONE = 0,
        HISTOGRAM_STRETCHING = 1,
        HISTOGRAM_EQUALIZATION = 2,
        BINARIZATION = 3,
        PERCENT_BLACK = 4,
        MEAN_ITERATIVE = 5,
    };
};

class ImageEffectDecorator : public ImageEffect {
  protected:
    ImageEffect *image_effect = nullptr;

  public:
    ImageEffectDecorator(ImageEffect *image_effect, int type = 0);
    ~ImageEffectDecorator();
    QImage apply(QImage image) override;
    ImageEffect *unlink_type(int type = 0) override;
};

#endif // IMAGEEFFECT_H
