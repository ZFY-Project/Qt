#include "diagramscene.h"

#include "core/element.h"

DiagramScene::DiagramScene(Document*doc,QObject *parent)
    :QGraphicsScene(parent),m_doc(doc)
{
    setItemIndexMethod(ItemIndexMethod::NoIndex);
    setSceneRect(0, 0, 800, 600);
    creatItems();

}

void DiagramScene::creatItems()
{
    if(!m_doc)
        return;
    for(Element*e :m_doc->allElements())
    {
        const QUuid id = e->getId();
        auto group = new DiagramGroup(m_doc,id);
        m_items.insert(id,group);
        addItem(group);
    }
}
