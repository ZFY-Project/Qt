#ifndef DIAGRAMVIEW_H
#define DIAGRAMVIEW_H

#include <QObject>
#include<QGraphicsView>

class DiagramView : public QGraphicsView
{
    Q_OBJECT
public:
    explicit DiagramView(QWidget*parent=nullptr);
};

#endif // DIAGRAMVIEW_H
