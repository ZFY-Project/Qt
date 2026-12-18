#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class Document;
class ElementLibraryPanel;
class PropertyPanel;
class DiagramScene;
class Element;

QT_BEGIN_NAMESPACE;
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
    QString displayName(Element*e)const;

    Document *m_doc = nullptr;
    DiagramScene* m_scene = nullptr;
    ElementLibraryPanel *m_libraryPanel = nullptr;          //图元库面板
    PropertyPanel *m_propertyPanel = nullptr;               //属性面板
};
#endif // MAINWINDOW_H
