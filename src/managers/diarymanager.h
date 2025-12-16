#ifndef DIARYMANAGER_H
#define DIARYMANAGER_H

#include <QObject>
#include <QList>
#include <QSet>
#include "models/entry.h"
#include "models/tag.h"
#include "models/user.h"
#include "commands/command.h"

class DiaryManager : public QObject
{
    Q_OBJECT

public:
    explicit DiaryManager(QObject* parent = nullptr);
    ~DiaryManager();

    void addEntry(const Entry& entry);
    void updateEntry(const Entry& entry);
    void deleteEntry(int id);
    Entry* findEntry(int id);
    QList<Entry> getAllEntries() const;

    QSet<Tag> getAllTags() const;
    void addTag(const Tag& tag);
    void removeTag(const Tag& tag);

    User user() const { return m_user; }
    void setUser(const User& user) { m_user = user; }

    void executeCommand(Command* command);
    void undo();
    bool canUndo() const { return !m_commandHistory.isEmpty(); }

signals:
    void entryAdded(const Entry& entry);
    void entryUpdated(const Entry& entry);
    void entryDeleted(int id);
    void tagAdded(const Tag& tag);
    void tagRemoved(const Tag& tag);

private:
    QList<Entry> m_entries;
    QSet<Tag> m_tags;
    User m_user;
    QList<Command*> m_commandHistory;
    int m_currentCommandIndex;
};

#endif

