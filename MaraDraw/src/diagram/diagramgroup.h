#ifndef DIAGRAMGROUP_H
#define DIAGRAMGROUP_H

#include<QGraphicsItemGroup>
#include<QUuid>

#include<core/document.h>

class DiagramGroup : public QGraphicsItemGroup
{
public:
    explicit DiagramGroup(Document * doc,QUuid id,QGraphicsItem*parent = nullptr);

protected:
    QVariant itemChange(GraphicsItemChange change,const QVariant &value)override;

private:
    Document * m_doc;
    QUuid m_id;

};

#endif // DIAGRAMGROUP_H
