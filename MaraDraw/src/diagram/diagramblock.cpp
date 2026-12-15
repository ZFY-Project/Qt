#include "diagramblock.h"

#include <QBrush>
#include <QPen>

#include "core/element.h"

DiagramBlock::DiagramBlock(Document*doc,QUuid id,QGraphicsItem*parent)
    :QGraphicsPathItem(parent),m_doc(doc),m_id(id)
{
    reBuild();
}

void DiagramBlock::reBuild()
{
    Element* e = m_doc ? m_doc->element(m_id) : nullptr;
    if(!e)
        return;
    auto rect = e->getGeometry();
    auto fillColor = e->getFillColor();
    auto strokeColor = e->getStrokeColor();
    auto lineWidth = e->getLineWidth();

    QPainterPath path;
    if (e->getType() == "rect")                 // 视图层唯一的类型分发点:按物种画
        path.addRect(QRectF(0, 0, rect.width(), rect.height()));   // 路径只画大小,位置归组pos
    else
        return;                                 // 未知/未实现的物种:暂不画(将来读extra里的路径数据)

    setPath(path);
    setBrush(fillColor);
    setPen(QPen(strokeColor,lineWidth));
}
