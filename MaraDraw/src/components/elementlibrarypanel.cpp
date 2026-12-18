#include "elementlibrarypanel.h"
#include "ui_elementlibrarypanel.h"
#include<core/library.h>
#include"diagram/diagramblock.h"

ElementLibraryPanel::ElementLibraryPanel(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ElementLibraryPanel)
{
    ui->setupUi(this);
    setFixedWidth(230);

    const QList<ElementTemplate> templates = ElementLibrary::loadLibraryJson();
    // 图元库:从 JSON 加载模板并填充面板
    loadLibrary(templates);

    connect(ui->elementLibrary, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        const int index = ui->elementLibrary->row(item);
        if (index >= 0 && index < m_templates.size())
            emit templateActivated(m_templates[index]);
    });
    setCount(templates.count());

    ui->elementLibrary->setIconSize(QSize(48, 36));
}

ElementLibraryPanel::~ElementLibraryPanel()
{
    delete ui;
}

void ElementLibraryPanel::loadLibrary(const QList<ElementTemplate>&templates)
{
    m_templates = templates;
    for (const ElementTemplate& t : templates) {
        QListWidgetItem* item = new QListWidgetItem(t.name, ui->elementLibrary);
        item->setIcon(DiagramBlock::previewIcon(t));
        item->setData(Qt::UserRole, t.type);
        item->setData(Qt::UserRole + 1, t.extra);
    }
}

void ElementLibraryPanel::setCount(int n)
{
    ui->countBadge->setText(QString::number(n));
}

