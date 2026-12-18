#ifndef DIAGRAMSCENE_H
#define DIAGRAMSCENE_H

#include <QObject>
#include <QGraphicsScene>
#include<QDrag>
#include<QDropEvent>

#include <core/document.h>
#include <core/library.h>
#include "diagramgroup.h"

class DiagramScene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit DiagramScene(Document*doc,QObject *parent = nullptr);
    QUuid addElement(const ElementTemplate& tmp);
    QList<QUuid> getSelectedIds() const;        //获取选中的图元id;

protected:
    //void dragEnterEvent(QGraphicsSceneDragDropEvent*event)override;
    //void dragMoveEvent(QGraphicsSceneDragDropEvent*event)override;
    //void dropEvent(QGraphicsSceneDragDropEvent*event)override;

private:
    void creatItems();                  //将m_items填充

    Document*m_doc;
    QHash<QUuid,DiagramGroup*>m_items;      //该场景中的全部图元集合
};

#endif // DIAGRAMSCENE_H
