#include "diagramscene.h"

#include "core/element.h"

DiagramScene::DiagramScene(Document*doc,QObject *parent)
    :QGraphicsScene(parent),m_doc(doc)
{
    setItemIndexMethod(ItemIndexMethod::NoIndex);
    setSceneRect(0, 0, 800, 600);
    creatItems();

}

QUuid DiagramScene::addElement(const ElementTemplate& tmp)
{
    QPointF center = sceneRect().center();
    QPointF topLeft = center - QPointF(tmp.defaultSize.width()  / 2,
                                       tmp.defaultSize.height() / 2);

    QRectF rect(topLeft, tmp.defaultSize);
    QString type = tmp.type;
    QUuid id = m_doc->createElement(type, rect,tmp.extra);
    DiagramGroup* group = new DiagramGroup(m_doc,id);
    addItem(group);
    m_items.insert(id,group);
    return id;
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

QList<QUuid> DiagramScene::getSelectedIds()const
{
    QList<QUuid>ids;
    for(auto it = m_items.begin();it!= m_items.end();it++)
    {
        if(it.value()->isSelected())
            ids.append(it.key());
    }
    return ids;
}