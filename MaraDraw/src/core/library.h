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
    QSizeF defaultSize;
    QColor fillColor;
    QColor strokeColor;
    double lineWidth = 1.0;
    QVariantMap extra;
};

namespace ElementLibrary {
    QList<ElementTemplate> loadLibraryJson(const QString& path = QStringLiteral(":/library.json"));

} // namespace Library



#endif // LIBRARY_H
