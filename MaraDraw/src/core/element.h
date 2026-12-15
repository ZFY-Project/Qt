#ifndef ELEMENT_H
#define ELEMENT_H

#include <QUuid>
#include <QRectF>
#include <QPointF>
#include <QColor>
#include <QString>
#include <QVariantMap>

class Element
{
public:
    Element();

    QUuid getId() const { return id; }

    QString getType() const { return type; }
    void setType(const QString& t) { type = t; }

    QRectF getGeometry() const { return geometry; }
    void setGeometry(const QRectF& rect) { geometry = rect; }

    QColor getFillColor() const { return fillColor; }
    void setFillColor(const QColor& color) { fillColor = color; }

    QColor getStrokeColor() const { return strokeColor; }
    void setStrokeColor(const QColor& color) { strokeColor = color; }

    double getLineWidth() const { return lineWidth; }
    void setLineWidth(double width) { lineWidth = width; }

    QVariantMap getExtra() const { return extra; }
    void setExtra(const QVariantMap& data) { extra = data; }

private:
    const QUuid id;              // 身份证:出生即定,永不改变
    QString type;                // 物种:"rect"/"diamond"/"edge"… 出生即定
    QRectF geometry;             // 位置+大小(位置的唯一账本在档案,视图由组 pos 代言)
    QColor fillColor;
    QColor strokeColor;
    double lineWidth;
    QVariantMap extra;           // 物种专属数据(将来:路径顶点、锚点表、文字内容…)
};

#endif // ELEMENT_H
