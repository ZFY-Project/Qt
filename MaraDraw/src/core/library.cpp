#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QDebug>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>

#include "library.h"


QList<ElementTemplate> ElementLibrary::loadLibraryJson(const QString& path)
{
    QList<ElementTemplate> result;

    // ① 打开文件(qrc 路径或磁盘路径都走 QFile)
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "图元库:无法打开" << path << ":" << file.errorString();
        return result;
    }

    // ② 字节 → JSON 树;解析失败(语法错误)防御
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
    if (doc.isNull()) {
        qWarning() << "图元库:JSON 解析失败:" << parseError.errorString();
        return result;
    }

    // ③ 根对象 + 版本检查
    const QJsonObject root = doc.object();
    const int version = root["version"].toInt();
    if (version != 1)
        qWarning() << "图元库:未知格式版本" << version << "(当前支持 1),尝试按最新解析";

    // ④ 遍历 shapes,逐条翻译成 ElementTemplate
    const QJsonArray shapes = root["shapes"].toArray();
    for (const QJsonValue& v : shapes) {
        const QJsonObject o = v.toObject();

        ElementTemplate t;
        t.type = o["type"].toString();
        t.name = o["name"].toString();
        if (t.type.isEmpty() || t.name.isEmpty()) {          // 必填字段缺失:跳过该条
            qWarning() << "图元库:条目缺少 type/name,已跳过";
            continue;
        }

        // 可选字段:defaultSize(嵌套数组)
        const QJsonArray sizeArr = o["defaultSize"].toArray();
        if (sizeArr.size() == 2)
            t.defaultSize = QSizeF(sizeArr[0].toDouble(), sizeArr[1].toDouble());

        // 可选字段:颜色(字符串转 QColor,无效则保留缺省)
        const QColor fill(o["fillColor"].toString());
        if (fill.isValid())
            t.fillColor = fill;
        const QColor stroke(o["strokeColor"].toString());
        if (stroke.isValid())
            t.strokeColor = stroke;

        // 可选字段:线宽(显式给过才采用)
        if (o.contains("lineWidth"))
            t.lineWidth = o["lineWidth"].toDouble();

        // 整个条目打包进 extra(将来拖拽时原样传给 createShape)
        t.extra = o.toVariantMap();

        result.append(t);
    }

    return result;
}