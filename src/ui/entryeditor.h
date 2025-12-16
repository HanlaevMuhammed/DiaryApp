#ifndef ENTRYEDITOR_H
#define ENTRYEDITOR_H

#include <QDialog>
#include <QTextEdit>
#include <QDateTimeEdit>
#include <QListWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QSet>
#include "models/entry.h"
#include "models/tag.h"

class DiaryManager;

class EntryEditor : public QDialog
{
    Q_OBJECT

public:
    explicit EntryEditor(DiaryManager* manager, QWidget* parent = nullptr);
    explicit EntryEditor(DiaryManager* manager, const Entry& entry, QWidget* parent = nullptr);
    
    Entry getEntry() const;

private slots:
    void addTag();
    void removeTag();
    void onTagTypeChanged(int index);

private:
    void setupUI();
    void loadEntry(const Entry& entry);
    
    QTextEdit* m_textEdit;
    QDateTimeEdit* m_dateEdit;
    QListWidget* m_tagsList;
    QLineEdit* m_tagNameEdit;
    QComboBox* m_tagTypeCombo;
    QPushButton* m_addTagButton;
    QPushButton* m_removeTagButton;
    
    DiaryManager* m_manager;
    Entry m_entry;
    QSet<Tag> m_currentTags;
};

#endif

