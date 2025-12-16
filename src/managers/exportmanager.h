#ifndef EXPORTMANAGER_H
#define EXPORTMANAGER_H

#include <QString>
#include <QList>
#include "models/entry.h"

class ExportManager
{
public:
    static bool exportToJson(const QString& filePath, const QList<Entry>& entries);
    static bool importFromJson(const QString& filePath, QList<Entry>& entries);
    static bool exportToText(const QString& filePath, const QList<Entry>& entries);
    static bool importFromText(const QString& filePath, QList<Entry>& entries);
};

#endif

