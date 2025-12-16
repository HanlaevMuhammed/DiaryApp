#include "addentrycommand.h"

AddEntryCommand::AddEntryCommand(DiaryManager* manager, const Entry& entry)
    : m_manager(manager)
    , m_entry(entry)
{
}

void AddEntryCommand::execute()
{
    m_manager->addEntry(m_entry);
}

void AddEntryCommand::undo()
{
    m_manager->deleteEntry(m_entry.id());
}

