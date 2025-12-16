#include "diarymanager.h"
#include <algorithm>
#include "commands/command.h"

DiaryManager::DiaryManager(QObject* parent)
    : QObject(parent)
    , m_currentCommandIndex(-1)
{
}

DiaryManager::~DiaryManager()
{
    qDeleteAll(m_commandHistory);
}

void DiaryManager::addEntry(const Entry& entry)
{
    m_entries.append(entry);
    emit entryAdded(entry);
}

void DiaryManager::updateEntry(const Entry& entry)
{
    for (auto& e : m_entries) {
        if (e.id() == entry.id()) {
            e = entry;
            emit entryUpdated(entry);
            return;
        }
    }
}

void DiaryManager::deleteEntry(int id)
{
    auto it = std::remove_if(m_entries.begin(), m_entries.end(),
                             [id](const Entry& e) { return e.id() == id; });
    if (it != m_entries.end()) {
        m_entries.erase(it, m_entries.end());
        emit entryDeleted(id);
    }
}

Entry* DiaryManager::findEntry(int id)
{
    for (auto& entry : m_entries) {
        if (entry.id() == id) {
            return &entry;
        }
    }
    return nullptr;
}

QList<Entry> DiaryManager::getAllEntries() const
{
    return m_entries;
}

QSet<Tag> DiaryManager::getAllTags() const
{
    return m_tags;
}

void DiaryManager::addTag(const Tag& tag)
{
    m_tags.insert(tag);
    emit tagAdded(tag);
}

void DiaryManager::removeTag(const Tag& tag)
{
    m_tags.remove(tag);
    emit tagRemoved(tag);
}

void DiaryManager::executeCommand(Command* command)
{
    command->execute();
    
    while (m_commandHistory.size() > m_currentCommandIndex + 1) {
        delete m_commandHistory.takeLast();
    }
    
    m_commandHistory.append(command);
    m_currentCommandIndex++;
}

void DiaryManager::undo()
{
    if (canUndo() && m_currentCommandIndex >= 0) {
        m_commandHistory[m_currentCommandIndex]->undo();
        m_currentCommandIndex--;
    }
}

