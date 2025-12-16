#include "editentrycommand.h"

EditEntryCommand::EditEntryCommand(DiaryManager* manager, const Entry& oldEntry, const Entry& newEntry)
    : m_manager(manager)
    , m_oldEntry(oldEntry)
    , m_newEntry(newEntry)
{
}

void EditEntryCommand::execute()
{
    m_manager->updateEntry(m_newEntry);
}

void EditEntryCommand::undo()
{
    m_manager->updateEntry(m_oldEntry);
}

