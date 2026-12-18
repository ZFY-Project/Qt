#ifndef DIAGRAMBLOCK_H
#define DIAGRAMBLOCK_H

#include<QGraphicsPathItem>
#include<QUuid>
#include<QPixmap>

#include<core/document.h>
#include<core/library.h>

class DiagramBlock : public QGraphicsPathItem
{
public:
    explicit DiagramBlock(Document*doc,QUuid id,QGraphicsItem*parent=nullptr);

    static QPixmap previewIcon(const ElementTemplate& et,QSize size = {68,48});

private:
    void reBuild();                     //创建
    static QPainterPath buildPath(const Element* e);

    Document * m_doc;                   //档案
    QUuid m_id;                         //档案具体条目
};

#endif // DIAGRAMBLOCK_H
