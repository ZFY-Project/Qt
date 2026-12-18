#include<QPainter>

#include "propertypanel.h"
#include "ui_propertypanel.h"

PropertyPanel::PropertyPanel(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PropertyPanel)
{
    ui->setupUi(this);
    setFixedWidth(230);

    //不透明度滑杆联动
    connect(ui->propOpacity,&QSlider::valueChanged,this,[this](int v)
    {
        ui->opacityValue->setText(QString::number(v) + '%');
    });

    clearSelection();
}

PropertyPanel::~PropertyPanel()
{
    delete ui;
}

void PropertyPanel::setSelection(const QString& typeName)
{
    ui->typeTag->setText(typeName);
    ui->selName->setText(typeName);
    ui->selBadge->setText("已选中");
    ui->selSub->setVisible(false);
    ui->inputArea->setVisible(true);
}

void PropertyPanel::clearSelection()
{
    ui->typeTag->setText("-");
    ui->selName->setText("未选中");
    ui->selBadge->setText("待选择");
    ui->selSub->setVisible(true);
    ui->inputArea->setVisible(false);
}

void PropertyPanel::setGeometryValues(double x, double y, double w, double h,
                                      QColor fillColor, QColor strokeColor, double lineWidth)
{
    ui->propX->setValue(x);
    ui->propY->setValue(y);
    ui->propW->setValue(w);
    ui->propH->setValue(h);
    ui->fillBtn->setIcon(makeColorIcon(fillColor));
    ui->strokeBtn->setIcon(makeColorIcon(strokeColor));
    ui->propLineWidth->setValue(lineWidth);
}

QIcon PropertyPanel::makeColorIcon(const QColor& c)
{
    QPixmap pix(12, 12);
    if (c.isValid()) {
        pix.fill(c);                        // 有颜色:整块填色
    } else {
        pix.fill(Qt::white);                // 无填充:白底 + 红斜杠示意
        QPainter p(&pix);
        p.setPen(QPen(Qt::red, 1));
        p.drawLine(1, 11, 11, 1);
        p.end();
    }
    return QIcon(pix);
}
