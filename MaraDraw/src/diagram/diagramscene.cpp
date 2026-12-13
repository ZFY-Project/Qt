#include "diagramscene.h"

DiagramScene::DiagramScene(Document*doc,QObject *parent)
    :QGraphicsScene(parent),m_doc(doc)
{
    setItemIndexMethod(ItemIndexMethod::NoIndex);
}

void DiagramScene::creatItems()
{
    if(!m_doc)
        return;
    for(Shape*s :m_doc->allShapes())
    {
        const QUuid id = s->getId();
        auto group = new DiagramGroup(m_doc,id);
        m_items.insert(id,group);
        addItem(group);
    }
}
