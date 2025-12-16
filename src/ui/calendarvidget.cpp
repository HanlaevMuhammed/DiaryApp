#include "calendarvidget.h"
#include <QVBoxLayout>
#include <QTextCharFormat>
#include <QBrush>
#include <QColor>
#include <QDate>
#include <QSet>
#include "models/entry.h"

CalendarWidget::CalendarWidget(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    m_calendar = new QCalendarWidget(this);
    m_calendar->setMinimumDate(QDate(1900, 1, 1));
    m_calendar->setMaximumDate(QDate(2200, 12, 31));
    layout->addWidget(m_calendar);
    
    connect(m_calendar, &QCalendarWidget::clicked, this, &CalendarWidget::onDateClicked);
}

void CalendarWidget::setEntries(const QList<Entry>& entries)
{
    m_entries = entries;
    updateCalendar();
}

void CalendarWidget::updateCalendar()
{
    QTextCharFormat defaultFormat;
    m_calendar->setDateTextFormat(QDate(), defaultFormat);
    
    QTextCharFormat entryFormat;
    entryFormat.setBackground(QBrush(QColor(100, 150, 255, 100)));
    entryFormat.setForeground(QBrush(Qt::black));
    
    QSet<QDate> datesWithEntries;
    for (const auto& entry : m_entries) {
        QDate entryDate = entry.date().date();
        datesWithEntries.insert(entryDate);
    }
    
    for (const QDate& date : datesWithEntries) {
        m_calendar->setDateTextFormat(date, entryFormat);
    }
}

void CalendarWidget::onDateClicked(const QDate& date)
{
    emit dateSelected(date);
}

