#include "entry.h"

int Entry::s_nextId = 1;

Entry::Entry()
    : m_id(s_nextId++)
    , m_date(QDateTime::currentDateTime())
{
}

Entry::Entry(const QString& text, const QDateTime& date)
    : m_id(s_nextId++)
    , m_text(text)
    , m_date(date)
{
}

void Entry::addTag(const Tag& tag)
{
    m_tags.insert(tag);
}

void Entry::removeTag(const Tag& tag)
{
    m_tags.remove(tag);
}

bool Entry::hasTag(const Tag& tag) const
{
    return m_tags.contains(tag);
}

QString Entry::title() const
{
    QString preview = m_text.left(30);
    if (m_text.length() > 30)
        preview += "...";
    return preview;
}

QString Entry::preview(int maxLength) const
{
    QString preview = m_text.left(maxLength);
    if (m_text.length() > maxLength)
        preview += "...";
    return preview;
}

