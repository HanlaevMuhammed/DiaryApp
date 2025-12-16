#ifndef ENTRY_H
#define ENTRY_H

#include <QString>
#include <QDateTime>
#include <QSet>
#include "tag.h"

class Entry
{
public:
    Entry();
    Entry(const QString& text, const QDateTime& date = QDateTime::currentDateTime());

    int id() const { return m_id; }
    void setId(int id) { m_id = id; }

    QString text() const { return m_text; }
    void setText(const QString& text) { m_text = text; }

    QDateTime date() const { return m_date; }
    void setDate(const QDateTime& date) { m_date = date; }

    QSet<Tag> tags() const { return m_tags; }
    void setTags(const QSet<Tag>& tags) { m_tags = tags; }
    void addTag(const Tag& tag);
    void removeTag(const Tag& tag);
    bool hasTag(const Tag& tag) const;

    QString title() const;
    QString preview(int maxLength = 50) const;

private:
    int m_id;
    QString m_text;
    QDateTime m_date;
    QSet<Tag> m_tags;

    static int s_nextId;
};

#endif

