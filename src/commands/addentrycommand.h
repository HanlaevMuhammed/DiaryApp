#ifndef ADDENTRYCOMMAND_H
#define ADDENTRYCOMMAND_H

#include "command.h"
#include "models/entry.h"
#include "managers/diarymanager.h"

class AddEntryCommand : public Command
{
public:
    AddEntryCommand(DiaryManager* manager, const Entry& entry);
    void execute() override;
    void undo() override;
    QString description() const override { return "Add Entry"; }

private:
    DiaryManager* m_manager;
    Entry m_entry;
};

#endif

