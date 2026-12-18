#ifndef DOCUMENT_H
#define DOCUMENT_H

#include<QHash>
#include<QUuid>
#include<QRectF>
#include<QPointF>
#include<QString>
#include <QVariantMap>

class Element;   // 前置声明:成员只用指针,完整定义留给 cpp

class Document
{
public:
    Document();
    ~Document();
    QUuid createElement(const QString& type, QRectF rect, QVariantMap extra = QVariantMap()); //图中增加图元,记录也增加
    bool moveShape(QUuid id, QPointF newPos);               //把指定图元挪到新位置(只改左上角坐标,宽高不变)
    bool removeShape(QUuid id);                             //移除记录并销毁档案本体(摘册+delete)
    Element* element(QUuid id) const;                       //通过id借阅图元档案(查无返回nullptr;只读,不准delete)
    int count() const;                                      //数据表中的数量
    QList<Element*> allElements() const;                    //数据表中全部的图元

private:
    QHash<QUuid,Element*>elements;                          //本文档包含的全部图元登记表
};

#endif // DOCUMENT_H
