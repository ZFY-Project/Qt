#include "shape.h"

Shape::Shape()
    :id(QUuid::createUuid())
    , geometry(0, 0, 100, 60)
    , fillColor(Qt::white)
    , strokeColor(Qt::black)
    , lineWidth(1.0)
{}
Shape::~Shape()
{}

