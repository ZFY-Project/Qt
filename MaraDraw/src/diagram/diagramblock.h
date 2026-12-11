#ifndef DIAGRAMBLOCK_H
#define DIAGRAMBLOCK_H

#include<QGraphicsPathItem>
#include<QUuid>

#include<core/document.h>

class DiagramBlock : public QGraphicsPathItem
{
public:
    explicit DiagramBlock(Document*doc,QUuid id,QGraphicsItem*parent=nullptr);

private:
    void reBuild();                     //创建
    Document * m_doc;                   //档案
    QUuid m_id;                           //档案具体条目
};

#endif // DIAGRAMBLOCK_H
