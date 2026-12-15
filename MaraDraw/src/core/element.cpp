#include "element.h"

Element::Element()
    : id(QUuid::createUuid())    // 出生即发号
    , geometry(0, 0, 100, 60)
    , fillColor(Qt::white)
    , strokeColor(Qt::black)
    , lineWidth(1.0)
{}
