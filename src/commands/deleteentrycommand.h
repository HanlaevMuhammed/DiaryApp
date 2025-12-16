#ifndef DELETEENTRYCOMMAND_H
#define DELETEENTRYCOMMAND_H

#include "command.h"
#include "models/entry.h"
#include "managers/diarymanager.h"

class DeleteEntryCommand : public Command
{
public:
    DeleteEntryCommand(DiaryManager* manager, const Entry& entry);
    void execute() override;
    void undo() override;
    QString description() const override { return "Delete Entry"; }

private:
    DiaryManager* m_manager;
    Entry m_entry;
};

#endif

