#include "entryeditor.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QMessageBox>
#include "managers/diarymanager.h"

EntryEditor::EntryEditor(DiaryManager* manager, QWidget* parent)
    : QDialog(parent)
    , m_manager(manager)
{
    setupUI();
    m_entry = Entry();
    m_entry.setDate(QDateTime::currentDateTime());
}

EntryEditor::EntryEditor(DiaryManager* manager, const Entry& entry, QWidget* parent)
    : QDialog(parent)
    , m_manager(manager)
    , m_entry(entry)
{
    setupUI();
    loadEntry(entry);
}

void EntryEditor::setupUI()
{
    setWindowTitle("Редактировать запись");
    setModal(true);
    resize(600, 500);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    QFormLayout* formLayout = new QFormLayout();
    m_dateEdit = new QDateTimeEdit(this);
    m_dateEdit->setCalendarPopup(true);
    m_dateEdit->setMinimumDate(QDate(2000, 1, 1));
    m_dateEdit->setMaximumDate(QDate(2100, 12, 31));
    m_dateEdit->setDateTime(QDateTime::currentDateTime());
    formLayout->addRow("Дата:", m_dateEdit);
    mainLayout->addLayout(formLayout);
    
    QLabel* textLabel = new QLabel("Текст:", this);
    mainLayout->addWidget(textLabel);
    m_textEdit = new QTextEdit(this);
    m_textEdit->setMinimumHeight(200);
    mainLayout->addWidget(m_textEdit);
    
    QLabel* tagsLabel = new QLabel("Теги:", this);
    mainLayout->addWidget(tagsLabel);
    
    QHBoxLayout* tagsLayout = new QHBoxLayout();
    m_tagNameEdit = new QLineEdit(this);
    m_tagNameEdit->setPlaceholderText("Название тега");
    m_tagTypeCombo = new QComboBox(this);
    m_tagTypeCombo->addItem("Тема", Tag::Theme);
    m_addTagButton = new QPushButton("Добавить тег", this);
    m_removeTagButton = new QPushButton("Удалить выбранный", this);
    
    tagsLayout->addWidget(m_tagNameEdit);
    tagsLayout->addWidget(m_tagTypeCombo);
    tagsLayout->addWidget(m_addTagButton);
    tagsLayout->addWidget(m_removeTagButton);
    mainLayout->addLayout(tagsLayout);
    
    m_tagsList = new QListWidget(this);
    m_tagsList->setMaximumHeight(150);
    mainLayout->addWidget(m_tagsList);
    
    QDialogButtonBox* buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    mainLayout->addWidget(buttonBox);
    
    connect(m_addTagButton, &QPushButton::clicked, this, &EntryEditor::addTag);
    connect(m_removeTagButton, &QPushButton::clicked, this, &EntryEditor::removeTag);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void EntryEditor::loadEntry(const Entry& entry)
{
    m_entry = entry;
    m_textEdit->setPlainText(entry.text());

    const QDate minDate(2000, 1, 1);
    const QDate maxDate(2100, 12, 31);
    QDateTime entryDate = entry.date();
    if (entryDate.date() < minDate) {
        entryDate.setDate(minDate);
    } else if (entryDate.date() > maxDate) {
        entryDate.setDate(maxDate);
    }
    m_dateEdit->setDateTime(entryDate);
    m_currentTags = entry.tags();
    
    m_tagsList->clear();
    for (const auto& tag : m_currentTags) {
        QString tagText = tag.name() + " (Тема)";
        m_tagsList->addItem(tagText);
    }
}

Entry EntryEditor::getEntry() const
{
    Entry entry = m_entry;
    entry.setText(m_textEdit->toPlainText());
    entry.setDate(m_dateEdit->dateTime());
    entry.setTags(m_currentTags);
    return entry;
}

void EntryEditor::addTag()
{
    QString tagName = m_tagNameEdit->text().trimmed();
    if (tagName.isEmpty()) {
        QMessageBox::warning(this, "Предупреждение", "Название тега не может быть пустым!");
        return;
    }
    
    Tag::TagType type = Tag::Theme;
    Tag tag(tagName, type);
    
    if (m_currentTags.contains(tag)) {
        QMessageBox::information(this, "Информация", "Такой тег уже существует!");
        return;
    }
    
    m_currentTags.insert(tag);
    
    QString tagText = tagName + " (Тема)";
    m_tagsList->addItem(tagText);
    m_tagNameEdit->clear();
}

void EntryEditor::removeTag()
{
    int row = m_tagsList->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "Информация", "Пожалуйста, выберите тег для удаления!");
        return;
    }
    
    QListWidgetItem* item = m_tagsList->takeItem(row);
    QString tagText = item->text();
    QString tagName = tagText.left(tagText.indexOf(" ("));
    
    Tag tagToRemove;
    for (const auto& tag : m_currentTags) {
        if (tag.name() == tagName) {
            tagToRemove = tag;
            break;
        }
    }
    
    m_currentTags.remove(tagToRemove);
    delete item;
}

void EntryEditor::onTagTypeChanged(int index)
{
    Q_UNUSED(index);
}

