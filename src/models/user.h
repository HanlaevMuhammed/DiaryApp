#ifndef USER_H
#define USER_H

#include <QString>

class User
{
public:
    User();
    User(const QString& name);

    QString name() const { return m_name; }
    void setName(const QString& name) { m_name = name; }

private:
    QString m_name;
};

#endif

