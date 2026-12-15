#ifndef LIBRARY_H
#define LIBRARY_H

#include <QList>
#include <QString>
#include <QColor>
#include <QSizeF>
#include <QVariantMap>

struct ElementTemplate
{
    QString type;
    QString name;
    QSize defaultSize;
    QColor fillColor;
    QColor strokeColor;
    double lineWidth = 1.0;
    QVariantMap extra;
};

namespace Library {
    QList<ElementTemplate> load(const QString& path = QStringLiteral(":/library.json"));


} // namespace Library



#endif // LIBRARY_H
