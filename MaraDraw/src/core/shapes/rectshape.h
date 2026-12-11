#ifndef RECTSHAPE_H
#define RECTSHAPE_H

#include"core/shape.h"

class RectShape : public Shape
{
public:
    RectShape();
    QString getTypeName() const override;
};

#endif // RECTSHAPE_H
