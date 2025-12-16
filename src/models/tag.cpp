#include "tag.h"

Tag::Tag()
    : m_type(Theme)
    , m_color(Qt::blue)
{
}

Tag::Tag(const QString& name, TagType type, const QColor& color)
    : m_name(name)
    , m_type(type)
    , m_color(color.isValid() ? color : Qt::blue)
{
}

bool Tag::operator==(const Tag& other) const
{
    return m_name == other.m_name && m_type == other.m_type;
}

bool Tag::operator<(const Tag& other) const
{
    if (m_type != other.m_type)
        return m_type < other.m_type;
    return m_name < other.m_name;
}

