#ifndef EDITENTRYCOMMAND_H
#define EDITENTRYCOMMAND_H

#include "command.h"
#include "models/entry.h"
#include "managers/diarymanager.h"

class EditEntryCommand : public Command
{
public:
    EditEntryCommand(DiaryManager* manager, const Entry& oldEntry, const Entry& newEntry);
    void execute() override;
    void undo() override;
    QString description() const override { return "Edit Entry"; }

private:
    DiaryManager* m_manager;
    Entry m_oldEntry;
    Entry m_newEntry;
};

#endif

