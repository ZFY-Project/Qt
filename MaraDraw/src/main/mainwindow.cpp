#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"diagram/diagramscene.h"
#include"diagram/diagramview.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("MaraDraw");
    setWindowIcon(QIcon(""));

    m_doc = new Document;
    QUuid idA = m_doc->createShape("rect",{100,100,80,60});
    QUuid idB = m_doc->createShape("rect",{300,200,120,80});
    m_doc->moveShape(idB, {400,200});

    DiagramScene* scene = new DiagramScene(m_doc);
    DiagramView* view = new DiagramView;
    view->setScene(scene);
    ui->editorTabs->addTab(view, "绘图1");
}

MainWindow::~MainWindow()
{
    delete ui;
}
