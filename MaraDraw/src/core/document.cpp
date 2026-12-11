#include "document.h"
#include "shapes/rectshape.h"

#include <QString>

Document::Document() {}

Document::~Document()
{
    for (Shape* s : shapes)
        delete s;
}

QUuid Document::createShape(QString type, QRectF rect)
{
    Shape* shape=nullptr;
    if(type == "rect")
    {
        shape = new RectShape();
    }
    if(!shape)
        return QUuid();
    QUuid id = shape->getId();
    shape->setGeometry(rect);
    shapes[id] = shape;
    return id;
}

bool Document::moveShape(QUuid id,QPointF newPos)
{
    Shape*s=shapes.value(id);
    if(!s)
        return false;
    s->setGeometry(QRectF(newPos,s->getGeometry().size()));
    return true;
}

bool Document::removeShape(QUuid id)
{
    if (!shapes.contains(id))
        return false;
    delete shapes.value(id);
    shapes.remove(id);
    return true;
}

Shape* Document::shape(QUuid id) const
{
    return shapes.value(id, nullptr);
}

int Document::count() const
{
    return shapes.count();
}

QList<Shape*> Document::allShapes() const
{
    QList<Shape*>shapes;
    return shapes;
}



