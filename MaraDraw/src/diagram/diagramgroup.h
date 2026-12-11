#ifndef DIAGRAMGROUP_H
#define DIAGRAMGROUP_H

#include<QGraphicsItemGroup>
#include<QUuid>

#include<core/document.h>

class DiagramGroup : public QGraphicsItemGroup
{
public:
    explicit DiagramGroup(Document * doc,QUuid id,QGraphicsItem*parent = nullptr);

private:
    Document * m_doc;
    QUuid m_id;

};

#endif // DIAGRAMGROUP_H
