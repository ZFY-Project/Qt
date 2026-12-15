#include "document.h"

#include <utility>

#include "element.h"

Document::Document() {}

Document::~Document()
{
    for (Element* e : std::as_const(elements))
        delete e;
}

QUuid Document::createShape(const QString& type, QRectF rect, QVariantMap extra)
{
    Element* e = new Element();       // 物种即数据:不需要工厂 if,type 就是档案的一个字段
    e->setType(type);
    e->setGeometry(rect);
    e->setExtra(extra);

    QUuid id = e->getId();
    elements.insert(id, e);
    return id;                        // 未知类型在本层不再防御:画布层按 type 决定画不画
}

bool Document::moveShape(QUuid id, QPointF newPos)
{
    Element* e = elements.value(id, nullptr);
    if (!e)
        return false;
    e->setGeometry(QRectF(newPos, e->getGeometry().size()));
    return true;
}

bool Document::removeShape(QUuid id)
{
    if (!elements.contains(id))
        return false;
    delete elements.value(id);
    elements.remove(id);
    return true;
}

Element* Document::element(QUuid id) const
{
    return elements.value(id, nullptr);
}

int Document::count() const
{
    return elements.count();
}

QList<Element*> Document::allElements() const
{
    return elements.values();
}
