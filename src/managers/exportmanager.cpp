#include "exportmanager.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QTextStream>
#include <QDateTime>
#include "models/tag.h"

bool ExportManager::exportToJson(const QString& filePath, const QList<Entry>& entries)
{
    QJsonArray entriesArray;
    
    for (const auto& entry : entries) {
        QJsonObject entryObj;
        entryObj["id"] = entry.id();
        entryObj["text"] = entry.text();
        entryObj["date"] = entry.date().toString(Qt::ISODate);
        
        QJsonArray tagsArray;
        for (const auto& tag : entry.tags()) {
            QJsonObject tagObj;
            tagObj["name"] = tag.name();
            tagObj["type"] = static_cast<int>(tag.type());
            tagObj["color"] = tag.color().name();
            tagsArray.append(tagObj);
        }
        entryObj["tags"] = tagsArray;
        
        entriesArray.append(entryObj);
    }
    
    QJsonDocument doc(entriesArray);
    QFile file(filePath);
    
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    
    file.write(doc.toJson());
    file.close();
    
    return true;
}

bool ExportManager::importFromJson(const QString& filePath, QList<Entry>& entries)
{
    QFile file(filePath);
    
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    
    if (!doc.isArray()) {
        return false;
    }
    
    QJsonArray entriesArray = doc.array();
    entries.clear();
    
    for (const QJsonValue& value : entriesArray) {
        QJsonObject entryObj = value.toObject();
        
        Entry entry;
        entry.setId(entryObj["id"].toInt());
        entry.setText(entryObj["text"].toString());
        
        QDateTime date = QDateTime::fromString(entryObj["date"].toString(), Qt::ISODate);
        if (date.isValid()) {
            entry.setDate(date);
        }
        
        QJsonArray tagsArray = entryObj["tags"].toArray();
        for (const QJsonValue& tagValue : tagsArray) {
            QJsonObject tagObj = tagValue.toObject();
            Tag tag(tagObj["name"].toString(),
                    static_cast<Tag::TagType>(tagObj["type"].toInt()),
                    QColor(tagObj["color"].toString()));
            entry.addTag(tag);
        }
        
        entries.append(entry);
    }
    
    return true;
}

bool ExportManager::exportToText(const QString& filePath, const QList<Entry>& entries)
{
    QFile file(filePath);
    
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    
    QTextStream out(&file);
    
    for (const auto& entry : entries) {
        out << "=== Entry #" << entry.id() << " ===\n";
        out << "Date: " << entry.date().toString("dd.MM.yyyy hh:mm") << "\n";
        
        if (!entry.tags().isEmpty()) {
            out << "Tags: ";
            QStringList tagNames;
            for (const auto& tag : entry.tags()) {
                tagNames << tag.name();
            }
            out << tagNames.join(", ") << "\n";
        }
        
        out << "\n" << entry.text() << "\n\n";
        out << "---\n\n";
    }
    
    file.close();
    return true;
}

bool ExportManager::importFromText(const QString& filePath, QList<Entry>& entries)
{
    QFile file(filePath);
    
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }
    
    QTextStream in(&file);
    
    QString content = in.readAll();
    file.close();
    
    QStringList sections = content.split("===");
    entries.clear();
    
    for (const QString& section : sections) {
        if (section.trimmed().isEmpty()) continue;
        
        QStringList lines = section.split("\n");
        if (lines.isEmpty()) continue;
        
        Entry entry;
        QString text;
        bool inTextSection = false;
        
        for (const QString& line : lines) {
            if (line.startsWith("Entry #")) {
                QString idStr = line.mid(7).trimmed();
                idStr = idStr.left(idStr.indexOf(" "));
                entry.setId(idStr.toInt());
            } else if (line.startsWith("Date:")) {
                QString dateStr = line.mid(5).trimmed();
                QDateTime date = QDateTime::fromString(dateStr, "dd.MM.yyyy hh:mm");
                if (date.isValid()) {
                    entry.setDate(date);
                }
            } else if (line.startsWith("Tags:")) {
                QString tagsStr = line.mid(5).trimmed();
                QStringList tagNames = tagsStr.split(",");
                for (const QString& tagName : tagNames) {
                    Tag tag(tagName.trimmed(), Tag::Theme);
                    entry.addTag(tag);
                }
            } else if (line == "---") {
                break;
            } else if (!line.trimmed().isEmpty() && !inTextSection && !line.startsWith("Entry #") && !line.startsWith("Date:") && !line.startsWith("Tags:")) {
                inTextSection = true;
                text = line;
            } else if (inTextSection) {
                text += "\n" + line;
            }
        }
        
        entry.setText(text.trimmed());
        if (!entry.text().isEmpty()) {
            entries.append(entry);
        }
    }
    
    return true;
}

