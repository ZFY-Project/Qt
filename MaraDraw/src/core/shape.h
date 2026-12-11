#ifndef SHAPE_H
#define SHAPE_H

#include<QUuid>
#include<QRectF>
#include<QColor>
#include<QString>

class Shape
{
public:
    Shape();
    virtual QString getTypeName() const = 0;                //图元类型
    virtual ~Shape();
    QUuid getId() const {return id;}                        //获取图元唯一id

    QRectF getGeometry() const {return geometry;}           //获取图元大小范围
    void setGeometry(QRectF rect){geometry=rect;}           //设置图元的大小范围

    QColor getFillColor() const {return fillColor;}         //获取图元填充色
    void setFillColor(QColor color){fillColor=color;}       //设置图元填充色

    QColor getStrokeColor() const {return strokeColor;}     //获取图元边缘色
    void setStrokeColor(QColor color){strokeColor=color;}   //设置图元边缘色

    double getLineWidth() const {return lineWidth;}         //获取图元线宽
    void setLineWidth(double width){lineWidth=width;}       //设置图元线宽

private:
    const QUuid id;                 //图元唯一id
    QRectF geometry;                //图元大小范围
    QColor fillColor;               //图元填充色
    QColor strokeColor;             //图元边缘色
    double lineWidth;               //图元线宽

};

#endif // SHAPE_H
