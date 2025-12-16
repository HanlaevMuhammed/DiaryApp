#ifndef CALENDARWIDGET_H
#define CALENDARWIDGET_H

#include <QWidget>
#include <QCalendarWidget>
#include <QList>
#include <QDate>
#include "models/entry.h"

class CalendarWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CalendarWidget(QWidget* parent = nullptr);
    void setEntries(const QList<Entry>& entries);
    void updateCalendar();

signals:
    void dateSelected(const QDate& date);

private slots:
    void onDateClicked(const QDate& date);

private:
    QCalendarWidget* m_calendar;
    QList<Entry> m_entries;
    
    void highlightDates();
};

#endif

