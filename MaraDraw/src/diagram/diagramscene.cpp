#include "diagramscene.h"

DiagramScene::DiagramScene(Document*doc,QObject *parent)
    :QGraphicsScene(parent),m_doc(doc)
{
    setItemIndexMethod(ItemIndexMethod::NoIndex);
}
