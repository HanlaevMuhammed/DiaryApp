#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QDate>
#include <QDateTime>
#include <QLabel>
#include "ui/entryeditor.h"
#include "commands/addentrycommand.h"
#include "commands/editentrycommand.h"
#include "commands/deleteentrycommand.h"
#include "models/tag.h"
#include "managers/exportmanager.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_diaryManager(new DiaryManager(this))
    , m_searchManager(new SearchManager())
{
    setupUI();
    setupMenuBar();
    setupToolBar();
    
    connect(m_diaryManager, &DiaryManager::entryAdded, this, &MainWindow::onEntriesChanged);
    connect(m_diaryManager, &DiaryManager::entryUpdated, this, &MainWindow::onEntriesChanged);
    connect(m_diaryManager, &DiaryManager::entryDeleted, this, &MainWindow::onEntriesChanged);
    
    refreshEntriesList();
}

MainWindow::~MainWindow()
{
    delete m_searchManager;
}

void MainWindow::setupUI()
{
    setWindowTitle("Личный дневник");
    resize(1000, 700);
    
    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);
    
    QHBoxLayout* mainLayout = new QHBoxLayout(m_centralWidget);
    
    QWidget* leftPanel = new QWidget();
    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);
    
    m_calendarWidget = new CalendarWidget(this);
    leftLayout->addWidget(m_calendarWidget);
    connect(m_calendarWidget, &CalendarWidget::dateSelected, this, &MainWindow::onDateSelected);
    
    QHBoxLayout* searchLayout = new QHBoxLayout();
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Поиск...");
    m_searchTypeCombo = new QComboBox(this);
    m_searchTypeCombo->addItem("По тексту", SearchManager::ByText);
    m_searchTypeCombo->addItem("По тегу", SearchManager::ByTag);
    m_searchTypeCombo->addItem("По дате", SearchManager::ByDate);
    m_searchButton = new QPushButton("Найти", this);
    searchLayout->addWidget(m_searchEdit);
    searchLayout->addWidget(m_searchTypeCombo);
    searchLayout->addWidget(m_searchButton);
    leftLayout->addLayout(searchLayout);
    
    QHBoxLayout* filterLayout = new QHBoxLayout();
    QLabel* monthLabel = new QLabel("Месяц:", this);
    m_filterMonthCombo = new QComboBox(this);
    m_filterMonthCombo->addItem("Все", QVariant());
    QDate currentDate = QDate::currentDate();
    for (int i = 1; i <= 12; ++i) {
        QDate date(currentDate.year(), i, 1);
        m_filterMonthCombo->addItem(date.toString("MMMM"), i);
    }
    filterLayout->addWidget(monthLabel);
    filterLayout->addWidget(m_filterMonthCombo);
    leftLayout->addLayout(filterLayout);
    
    m_entriesList = new QListWidget(this);
    m_entriesList->setMinimumWidth(300);
    leftLayout->addWidget(m_entriesList);
    
    QHBoxLayout* buttonsLayout = new QHBoxLayout();
    m_addButton = new QPushButton("Добавить", this);
    m_editButton = new QPushButton("Редактировать", this);
    m_deleteButton = new QPushButton("Удалить", this);
    m_undoButton = new QPushButton("Отменить", this);
    buttonsLayout->addWidget(m_addButton);
    buttonsLayout->addWidget(m_editButton);
    buttonsLayout->addWidget(m_deleteButton);
    buttonsLayout->addWidget(m_undoButton);
    leftLayout->addLayout(buttonsLayout);
    
    m_entryDetails = new QTextEdit(this);
    m_entryDetails->setReadOnly(true);
    
    m_splitter = new QSplitter(Qt::Horizontal, this);
    m_splitter->addWidget(leftPanel);
    m_splitter->addWidget(m_entryDetails);
    m_splitter->setStretchFactor(0, 1);
    m_splitter->setStretchFactor(1, 2);
    
    mainLayout->addWidget(m_splitter);
    
    connect(m_addButton, &QPushButton::clicked, this, &MainWindow::onAddEntry);
    connect(m_editButton, &QPushButton::clicked, this, &MainWindow::onEditEntry);
    connect(m_deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteEntry);
    connect(m_undoButton, &QPushButton::clicked, this, &MainWindow::onUndo);
    connect(m_searchButton, &QPushButton::clicked, this, &MainWindow::onSearch);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &MainWindow::onSearch);
    connect(m_entriesList, &QListWidget::itemSelectionChanged, this, &MainWindow::onEntrySelected);
    connect(m_filterMonthCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onFilterChanged);
    
    statusBar()->showMessage("Готово");
}

void MainWindow::setupMenuBar()
{
    QMenu* fileMenu = menuBar()->addMenu("Файл");
    QAction* exportAction = fileMenu->addAction("Экспорт...");
    QAction* importAction = fileMenu->addAction("Импорт...");
    fileMenu->addSeparator();
    QAction* exitAction = fileMenu->addAction("Выход");
    
    connect(exportAction, &QAction::triggered, this, &MainWindow::onExport);
    connect(importAction, &QAction::triggered, this, &MainWindow::onImport);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
}

void MainWindow::setupToolBar()
{
    QToolBar* toolBar = addToolBar("Главная");
    toolBar->addAction("Добавить запись", this, &MainWindow::onAddEntry);
    toolBar->addAction("Экспорт", this, &MainWindow::onExport);
    toolBar->addAction("Импорт", this, &MainWindow::onImport);
}

void MainWindow::onAddEntry()
{
    EntryEditor editor(m_diaryManager, this);
    if (editor.exec() == QDialog::Accepted) {
        Entry entry = editor.getEntry();
        AddEntryCommand* cmd = new AddEntryCommand(m_diaryManager, entry);
        m_diaryManager->executeCommand(cmd);
    }
}

void MainWindow::onEditEntry()
{
    QListWidgetItem* item = m_entriesList->currentItem();
    if (!item) {
        QMessageBox::information(this, "Информация", "Пожалуйста, выберите запись для редактирования!");
        return;
    }
    
    int entryId = item->data(Qt::UserRole).toInt();
    Entry* entry = m_diaryManager->findEntry(entryId);
    if (!entry) {
        return;
    }
    
    Entry oldEntry = *entry;
    EntryEditor editor(m_diaryManager, oldEntry, this);
    if (editor.exec() == QDialog::Accepted) {
        Entry newEntry = editor.getEntry();
        newEntry.setId(oldEntry.id());
        EditEntryCommand* cmd = new EditEntryCommand(m_diaryManager, oldEntry, newEntry);
        m_diaryManager->executeCommand(cmd);
    }
}

void MainWindow::onDeleteEntry()
{
    QListWidgetItem* item = m_entriesList->currentItem();
    if (!item) {
        QMessageBox::information(this, "Информация", "Пожалуйста, выберите запись для удаления!");
        return;
    }
    
    int entryId = item->data(Qt::UserRole).toInt();
    Entry* entry = m_diaryManager->findEntry(entryId);
    if (!entry) {
        return;
    }
    
    int ret = QMessageBox::question(this, "Подтверждение", "Вы уверены, что хотите удалить эту запись?",
                                    QMessageBox::Yes | QMessageBox::No);
    if (ret == QMessageBox::Yes) {
        DeleteEntryCommand* cmd = new DeleteEntryCommand(m_diaryManager, *entry);
        m_diaryManager->executeCommand(cmd);
        clearEntryDetails();
    }
}

void MainWindow::onEntrySelected()
{
    QListWidgetItem* item = m_entriesList->currentItem();
    if (!item) {
        clearEntryDetails();
        return;
    }
    
    int entryId = item->data(Qt::UserRole).toInt();
    Entry* entry = m_diaryManager->findEntry(entryId);
    if (entry) {
        showEntryDetails(*entry);
        m_currentEntry = *entry;
    }
}

void MainWindow::onSearch()
{
    QString query = m_searchEdit->text();
    if (query.isEmpty()) {
        refreshEntriesList();
        return;
    }
    
    SearchManager::SearchType type = static_cast<SearchManager::SearchType>(
        m_searchTypeCombo->currentData().toInt());
    
    m_searchManager->setStrategy(type);
    m_filteredEntries = m_searchManager->search(m_allEntries, query);
    updateEntriesList(m_filteredEntries);
}

void MainWindow::onFilterChanged()
{
    QList<Entry> filtered = m_allEntries;
    
    QVariant monthData = m_filterMonthCombo->currentData();
    if (monthData.isValid()) {
        int month = monthData.toInt();
        int year = QDate::currentDate().year();
        m_searchManager->setStrategy(SearchManager::ByMonth, QString("%1-%2").arg(year).arg(month, 2, 10, QChar('0')));
        filtered = m_searchManager->search(filtered, "");
    }
    
    m_filteredEntries = filtered;
    updateEntriesList(m_filteredEntries);
}

void MainWindow::onDateSelected(const QDate& date)
{
    m_searchManager->setStrategy(SearchManager::ByDate);
    m_filteredEntries = m_searchManager->search(m_allEntries, date.toString(Qt::ISODate));
    updateEntriesList(m_filteredEntries);
}

void MainWindow::onExport()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Экспорт дневника", "",
                                                    "JSON файлы (*.json);;Текстовые файлы (*.txt)");
    if (fileName.isEmpty()) {
        return;
    }
    
    bool success = false;
    if (fileName.endsWith(".json")) {
        success = ExportManager::exportToJson(fileName, m_allEntries);
    } else {
        success = ExportManager::exportToText(fileName, m_allEntries);
    }
    
    if (success) {
        QMessageBox::information(this, "Успех", "Дневник успешно экспортирован!");
    } else {
        QMessageBox::warning(this, "Ошибка", "Не удалось экспортировать дневник!");
    }
}

void MainWindow::onImport()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Импорт дневника", "",
                                                    "JSON файлы (*.json);;Текстовые файлы (*.txt)");
    if (fileName.isEmpty()) {
        return;
    }
    
    QList<Entry> importedEntries;
    bool success = false;
    if (fileName.endsWith(".json")) {
        success = ExportManager::importFromJson(fileName, importedEntries);
    } else {
        success = ExportManager::importFromText(fileName, importedEntries);
    }
    
    if (success) {
        for (const auto& entry : importedEntries) {
            AddEntryCommand* cmd = new AddEntryCommand(m_diaryManager, entry);
            m_diaryManager->executeCommand(cmd);
        }
        QMessageBox::information(this, "Успех", QString("Импортировано %1 записей!").arg(importedEntries.size()));
    } else {
        QMessageBox::warning(this, "Ошибка", "Не удалось импортировать дневник!");
    }
}

void MainWindow::onUndo()
{
    if (m_diaryManager->canUndo()) {
        m_diaryManager->undo();
    } else {
        QMessageBox::information(this, "Информация", "Нечего отменять!");
    }
}

void MainWindow::refreshEntriesList()
{
    m_allEntries = m_diaryManager->getAllEntries();
    m_filteredEntries = m_allEntries;
    updateEntriesList(m_filteredEntries);
    
    m_calendarWidget->setEntries(m_allEntries);
    
}

void MainWindow::updateEntriesList(const QList<Entry>& entries)
{
    m_entriesList->clear();
    
    for (const auto& entry : entries) {
        QListWidgetItem* item = new QListWidgetItem();
        QString text = QString("%1 - %2")
                          .arg(entry.date().toString("dd.MM.yyyy hh:mm"))
                          .arg(entry.title());
        item->setText(text);
        item->setData(Qt::UserRole, entry.id());
        m_entriesList->addItem(item);
    }
    
    statusBar()->showMessage(QString("Всего записей: %1").arg(entries.size()));
}

void MainWindow::showEntryDetails(const Entry& entry)
{
    QString details;
    details += QString("<h2>Запись #%1</h2>").arg(entry.id());
    details += QString("<p><b>Дата:</b> %1</p>").arg(entry.date().toString("dd.MM.yyyy hh:mm"));
    
    if (!entry.tags().isEmpty()) {
        details += "<p><b>Теги:</b> ";
        QStringList tagNames;
        for (const auto& tag : entry.tags()) {
            tagNames << tag.name();
        }
        details += tagNames.join(", ");
        details += "</p>";
    }
    
    details += "<hr>";
    details += QString("<p>%1</p>").arg(entry.text().toHtmlEscaped().replace("\n", "<br>"));
    
    m_entryDetails->setHtml(details);
}

void MainWindow::clearEntryDetails()
{
    m_entryDetails->clear();
    m_currentEntry = Entry();
}

void MainWindow::onEntriesChanged()
{
    refreshEntriesList();
    if (!m_diaryManager->findEntry(m_currentEntry.id())) {
        clearEntryDetails();
    }
}

