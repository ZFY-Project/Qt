#ifndef PROPERTYPANEL_H
#define PROPERTYPANEL_H

#include <QWidget>

namespace Ui {
class PropertyPanel;
}

class PropertyPanel : public QWidget
{
    Q_OBJECT

public:
    explicit PropertyPanel(QWidget *parent = nullptr);
    void setSelection(const QString& typeName);                     //设置选中状态
    void clearSelection();                                          //清除选中状态
    void setGeometryValues(double x, double y, double w, double h,
                           QColor fillColor, QColor strokeColor, double lineWidth); //填充几何属性
    ~PropertyPanel();

private:
    Ui::PropertyPanel *ui;
    QIcon makeColorIcon(const QColor& c);                           //颜色刷在属性板上
};

#endif // PROPERTYPANEL_H
