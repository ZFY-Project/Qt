#include "document.h"

#include <utility>

#include "element.h"

Document::Document() {}

Document::~Document()
{
    for (Element* e : std::as_const(elements))
        delete e;
}

QUuid Document::createElement(const QString& type, QRectF rect, QVariantMap extra)
{
    Element* e = new Element();
    e->setType(type);
    e->setGeometry(rect);
    e->setExtra(extra);

    const QColor fill(extra.value("fillColor").toString());
    if (fill.isValid())
        e->setFillColor(fill);
    const QColor stroke(extra.value("strokeColor").toString());
    if (stroke.isValid())
        e->setStrokeColor(stroke);
    if (extra.contains("lineWidth"))
        e->setLineWidth(extra.value("lineWidth").toDouble());

    QUuid id = e->getId();
    elements.insert(id, e);
    return id;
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
