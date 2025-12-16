#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QSplitter>
#include "models/entry.h"
#include "managers/diarymanager.h"
#include "managers/searchmanager.h"
#include "ui/calendarvidget.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onAddEntry();
    void onEditEntry();
    void onDeleteEntry();
    void onEntrySelected();
    void onSearch();
    void onFilterChanged();
    void onDateSelected(const QDate& date);
    void onExport();
    void onImport();
    void onUndo();
    void refreshEntriesList();
    void onEntriesChanged();

private:
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void updateEntriesList(const QList<Entry>& entries);
    void showEntryDetails(const Entry& entry);
    void clearEntryDetails();
    
    QWidget* m_centralWidget;
    QSplitter* m_splitter;
    QListWidget* m_entriesList;
    QTextEdit* m_entryDetails;
    QLineEdit* m_searchEdit;
    QComboBox* m_searchTypeCombo;
    QComboBox* m_filterMonthCombo;
    QPushButton* m_addButton;
    QPushButton* m_editButton;
    QPushButton* m_deleteButton;
    QPushButton* m_searchButton;
    QPushButton* m_undoButton;
    CalendarWidget* m_calendarWidget;
    
    DiaryManager* m_diaryManager;
    SearchManager* m_searchManager;
    
    QList<Entry> m_allEntries;
    QList<Entry> m_filteredEntries;
    Entry m_currentEntry;
};

#endif

