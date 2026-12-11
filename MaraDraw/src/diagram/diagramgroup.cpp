#include "diagramgroup.h"
#include "diagramblock.h"

DiagramGroup::DiagramGroup(Document * doc,QUuid id,QGraphicsItem*parent)
    :QGraphicsItemGroup(parent),m_doc(doc),m_id(id)
{
    DiagramBlock * blockBody = new DiagramBlock(doc,id);
    addToGroup(blockBody);
}
