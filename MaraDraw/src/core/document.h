#ifndef DOCUMENT_H
#define DOCUMENT_H

#include<QHash>
#include<QUuid>
#include<QRectF>
#include<QPointF>

#include<core/shape.h>

class Document
{
public:
    Document();
    ~Document();
    QUuid createShape(QString type, QRectF rect);           //图中增加图元，记录也增加
    bool moveShape(QUuid id, QPointF newPos);               //把指定图元挪到新位置(只改左上角坐标,宽高不变)
    bool removeShape(QUuid id);                             //移除图元的记录，消除数据档案
    Shape* shape(QUuid id) const;                           //通过id去查找shape对象
    int count() const;                                      //数据表中的数量
    QList<Shape*>allShapes() const;                                 //数据表中全部的图元

private:
    QHash<QUuid,Shape*>shapes;                              //本文档包含的全部图元登记表
};

#endif // DOCUMENT_H
