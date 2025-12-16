#ifndef TAG_H
#define TAG_H

#include <QString>
#include <QColor>
#include <QDateTime>

class Tag
{
public:
    enum TagType {
        Theme
    };

    Tag();
    Tag(const QString& name, TagType type, const QColor& color = QColor());

    QString name() const { return m_name; }
    void setName(const QString& name) { m_name = name; }

    TagType type() const { return m_type; }
    void setType(TagType type) { m_type = type; }

    QColor color() const { return m_color; }
    void setColor(const QColor& color) { m_color = color; }

    bool operator==(const Tag& other) const;
    bool operator<(const Tag& other) const;

private:
    QString m_name;
    TagType m_type;
    QColor m_color;
};

inline uint qHash(const Tag& tag, uint seed = 0)
{
    return qHash(tag.name(), seed) ^ qHash(static_cast<int>(tag.type()), seed);
}

#endif

