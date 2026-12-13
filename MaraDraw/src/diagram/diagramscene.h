#ifndef DIAGRAMSCENE_H
#define DIAGRAMSCENE_H

#include <QObject>
#include <QGraphicsScene>

#include <core/document.h>
#include "diagramgroup.h"

class DiagramScene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit DiagramScene(Document*doc,QObject *parent = nullptr);

private:
    void creatItems();                //将m_items填充
    Document*m_doc;
    QHash<QUuid,DiagramGroup*>m_items;      //该场景中的全部图元集合
};

#endif // DIAGRAMSCENE_H
