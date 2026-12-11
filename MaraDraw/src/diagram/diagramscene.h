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
    Document*m_doc;
    QHash<QUuid,DiagramGroup*>m_items;
};

#endif // DIAGRAMSCENE_H
