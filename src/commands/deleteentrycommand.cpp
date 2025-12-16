#include "deleteentrycommand.h"

DeleteEntryCommand::DeleteEntryCommand(DiaryManager* manager, const Entry& entry)
    : m_manager(manager)
    , m_entry(entry)
{
}

void DeleteEntryCommand::execute()
{
    m_manager->deleteEntry(m_entry.id());
}

void DeleteEntryCommand::undo()
{
    m_manager->addEntry(m_entry);
}

