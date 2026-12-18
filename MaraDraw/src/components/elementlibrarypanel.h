#ifndef ELEMENTLIBRARYPANEL_H
#define ELEMENTLIBRARYPANEL_H

#include <QWidget>

#include<core/library.h>

namespace Ui {
class ElementLibraryPanel;
}

class ElementLibraryPanel : public QWidget
{
    Q_OBJECT

public:
    explicit ElementLibraryPanel(QWidget *parent = nullptr);

    void loadLibrary(const QList<ElementTemplate>&templates);
    ~ElementLibraryPanel();

signals:
    void templateActivated(const ElementTemplate& t);

private:
    Ui::ElementLibraryPanel *ui;
    QList<ElementTemplate> m_templates;

    void setCount(int n);
};

#endif // ELEMENTLIBRARYPANEL_H
