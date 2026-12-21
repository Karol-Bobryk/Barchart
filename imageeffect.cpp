#include "imageeffect.h"
#include <QDebug>

ImageEffectDecorator::ImageEffectDecorator(ImageEffect *image_effect, int type)
    : image_effect(image_effect) {
    this->type = type;
}

QImage ImageEffectDecorator::apply(QImage image) {
    if (!image_effect)
        return image;
    qInfo() << "debug, current type: " << getType();
    qInfo() << "debug, current type: " << getType();
    qInfo() << "debug, image_effect: " << image_effect;
    qInfo() << "debug, image_effect->type(): " << image_effect->getType();
    return image_effect->apply(image);
}

// remember to check the head
ImageEffect *ImageEffectDecorator::unlink_type(int type) {

    qInfo() << "Judging deletion of type: " << type;
    ImageEffect *next_node = nullptr;

    if (image_effect) {
        next_node = image_effect->unlink_type(type);
    }

    if (next_node != image_effect) {
        qInfo() << "Deleting the child effect of type: "
                << image_effect->getType();

        delete image_effect;
        image_effect = next_node;
    }

    if (this->type == type) {
        image_effect = nullptr;
        return next_node;
    }
    return this;
}

int ImageEffect::getType() { return this->type; }

ImageEffectDecorator::~ImageEffectDecorator() { delete image_effect; }
