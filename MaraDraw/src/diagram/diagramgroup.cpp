#include "diagramgroup.h"
#include "diagramblock.h"

#include "core/element.h"

DiagramGroup::DiagramGroup(Document * doc,QUuid id,QGraphicsItem*parent)
    :QGraphicsItemGroup(parent),m_doc(doc),m_id(id)
{
    DiagramBlock * blockBody = new DiagramBlock(doc,id);
    addToGroup(blockBody);
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemIsSelectable);

    Element* e = doc ? doc->element(id) : nullptr;
    if (e)
        setPos(e->getGeometry().topLeft());
}

QVariant DiagramGroup::itemChange(GraphicsItemChange change,const QVariant &value)
{
    if(change == QGraphicsItem::ItemPositionHasChanged &&m_doc)
        m_doc->moveShape(m_id,pos());
    return QGraphicsItemGroup::itemChange(change,value);
}
