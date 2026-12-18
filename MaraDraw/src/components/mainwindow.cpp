#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"diagram/diagramscene.h"
#include"diagram/diagramview.h"
#include"components/elementlibrarypanel.h"
#include"components/propertypanel.h"
#include "core/element.h"

#include <QToolBar>
#include <QHBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("MaraDraw");
    setWindowIcon(QIcon(""));

    m_doc = new Document;
    m_scene = new DiagramScene(m_doc);
    DiagramView* view = new DiagramView;
    view->setScene(m_scene);
    ui->editorTabs->addTab(view, "绘图1");

    // Ribbon 通栏:整个页签控件放进顶部工具栏区(横贯顶层,面板从其下开始)
    QToolBar* ribbonBar = new QToolBar(this);
    ribbonBar->setMovable(false);
    ribbonBar->addWidget(ui->ribbonTabs);
    addToolBar(Qt::TopToolBarArea, ribbonBar);

    // 图元库面板:
    m_libraryPanel = new ElementLibraryPanel(this);
    new QHBoxLayout(ui->leftSlot);
    ui->leftSlot->layout()->setContentsMargins(0, 0, 0, 0);
    ui->leftSlot->layout()->addWidget(m_libraryPanel);

    // 属性面板:
    m_propertyPanel = new PropertyPanel(this);
    new QHBoxLayout(ui->rightSlot);
    ui->rightSlot->layout()->setContentsMargins(0, 0, 0, 0);
    ui->rightSlot->layout()->addWidget(m_propertyPanel);

    ui->bodyLayout->setAlignment(ui->libraryToggle, Qt::AlignVCenter);
    ui->bodyLayout->setAlignment(ui->propertyToggle, Qt::AlignVCenter);
    //信号连接
    connect(ui->libraryToggle,&QToolButton::clicked,this,[this]()
    {
        const bool visible = !ui->leftSlot->isVisible();
        ui->leftSlot->setVisible(visible);
        ui->libraryToggle->setText(visible ? "<\n收\n起" : "›\n图\n元\n库");
    });

    connect(ui->propertyToggle,&QToolButton::clicked,this,[this]()
    {
        const bool visible = !ui->rightSlot->isVisible();
        ui->rightSlot->setVisible(visible);
        ui->propertyToggle->setText(visible ? "<\n收\n起" : "›\n属\n性");
    });

    connect(m_libraryPanel,&ElementLibraryPanel::templateActivated,m_scene,&DiagramScene::addElement);

    connect(m_scene, &QGraphicsScene::selectionChanged, this, [this] {
        const QList<QUuid> ids = m_scene->getSelectedIds();

        switch (ids.size())
        {
        case 0:                                            // 点了空白/取消
            m_propertyPanel->clearSelection();
            break;
        case 1:                                            // 单选:回显
        {
            Element* e = m_doc->element(ids.first());      // 凭 id 查档案
            m_propertyPanel->setSelection(displayName(e));
            m_propertyPanel->setGeometryValues(e->getGeometry().x(),    e->getGeometry().y(),
                                              e->getGeometry().width(), e->getGeometry().height(),
                                              e->getFillColor(), e->getStrokeColor(),
                                              e->getLineWidth());
            break;
        }
        default:                                           // 多选:阶段四填充
            break;
        }
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::displayName(Element* e) const
{
    const QString name = e->getExtra().value("name").toString();  // 先翻袋子:创建时存的名字("矩形")
    return name.isEmpty() ? e->getType() : name;               // 袋里没有 → 退回类型("rect")
}
