#include "diagramblock.h"

#include <QBrush>
#include <QPen>
#include <QPainter>

#include "core/element.h"

DiagramBlock::DiagramBlock(Document*doc,QUuid id,QGraphicsItem*parent)
    :QGraphicsPathItem(parent),m_doc(doc),m_id(id)
{
    reBuild();
}

QPainterPath DiagramBlock::buildPath(const Element* e)
{
    QPainterPath path;
    if (!e) return path;
    if (e->getType() == "rect")
        path.addRect(QRectF(0, 0, e->getGeometry().width(), e->getGeometry().height()));
    return path;
}

void DiagramBlock::reBuild()
{
    Element* e = m_doc ? m_doc->element(m_id) : nullptr;
    if(!e)
        return;
    auto path = buildPath(e);
    setPath(path);
    setBrush(e->getFillColor());
    setPen(QPen(e->getStrokeColor(),e->getLineWidth()));
}

QPixmap DiagramBlock::previewIcon(const ElementTemplate& et,QSize size)
{
    Element tmp;
    tmp.setType(et.type);
    tmp.setGeometry(QRectF(QPointF(0, 0), et.defaultSize));
    tmp.setFillColor(et.fillColor);
    tmp.setStrokeColor(et.strokeColor);
    tmp.setLineWidth(et.lineWidth);

    const QPainterPath path = buildPath(&tmp);

    QPixmap pix(size);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);

    const QRectF bounds = path.boundingRect();
    const qreal scale = qMin(size.width()/bounds.width(),size.height()/bounds.height());
    p.translate((size.width()  - bounds.width()  * scale) / 2 - bounds.left()  * scale,
                (size.height() - bounds.height() * scale) / 2 - bounds.top()   * scale);
    p.scale(scale, scale);

    p.setBrush(tmp.getFillColor());
    p.setPen(QPen(tmp.getStrokeColor(), tmp.getLineWidth() * 2));   // 小图标上线条加粗一倍,否则细如发丝
    p.drawPath(path);
    p.end();

    return pix;
}