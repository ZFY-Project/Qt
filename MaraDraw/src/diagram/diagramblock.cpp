#include "diagramblock.h"

#include <QBrush>
#include <QPen>

DiagramBlock::DiagramBlock(Document*doc,QUuid id,QGraphicsItem*parent)
    :QGraphicsPathItem(parent),m_doc(doc),m_id(id)
{
    reBuild();
}

void DiagramBlock::reBuild()
{
    Shape * s = m_doc?m_doc->shape(m_id) : nullptr;
    if(!s)
        return;
    auto rect = s->getGeometry();
    auto fillColor = s->getFillColor();
    auto strokeColor = s->getStrokeColor();
    auto lineWidth = s->getLineWidth();

    QPainterPath path;
    path.addRect(rect);
    setPath(path);
    setBrush(fillColor);
    setPen(QPen(strokeColor,lineWidth));
}
