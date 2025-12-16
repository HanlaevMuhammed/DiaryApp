#include "searchmanager.h"
#include <QDate>
#include <QDateTime>
#include "models/tag.h"

QList<Entry> TagSearchStrategy::search(const QList<Entry>& entries, const QString& query)
{
    QList<Entry> result;
    QString lowerQuery = query.toLower();
    
    for (const auto& entry : entries) {
        for (const auto& tag : entry.tags()) {
            if (tag.name().toLower().contains(lowerQuery)) {
                result.append(entry);
                break;
            }
        }
    }
    
    return result;
}

QList<Entry> DateSearchStrategy::search(const QList<Entry>& entries, const QString& query)
{
    QList<Entry> result;
    QDate searchDate = QDate::fromString(query, Qt::ISODate);
    
    if (!searchDate.isValid()) {
        searchDate = QDate::fromString(query, "dd.MM.yyyy");
    }
    
    if (searchDate.isValid()) {
        for (const auto& entry : entries) {
            if (entry.date().date() == searchDate) {
                result.append(entry);
            }
        }
    }
    
    return result;
}

QList<Entry> TextSearchStrategy::search(const QList<Entry>& entries, const QString& query)
{
    QList<Entry> result;
    QString lowerQuery = query.toLower();
    
    for (const auto& entry : entries) {
        if (entry.text().toLower().contains(lowerQuery)) {
            result.append(entry);
        }
    }
    
    return result;
}

MonthFilterStrategy::MonthFilterStrategy(int month, int year)
    : m_month(month)
    , m_year(year)
{
}

QList<Entry> MonthFilterStrategy::search(const QList<Entry>& entries, const QString& query)
{
    Q_UNUSED(query);
    QList<Entry> result;
    
    for (const auto& entry : entries) {
        QDate entryDate = entry.date().date();
        if (entryDate.month() == m_month && entryDate.year() == m_year) {
            result.append(entry);
        }
    }
    
    return result;
}

SearchManager::SearchManager()
    : m_strategy(nullptr)
    , m_ownsStrategy(false)
{
}

SearchManager::~SearchManager()
{
    if (m_ownsStrategy) {
        delete m_strategy;
    }
}

void SearchManager::setStrategy(SearchType type, const QString& additionalParam)
{
    if (m_ownsStrategy && m_strategy) {
        delete m_strategy;
    }
    
    m_ownsStrategy = true;
    
    switch (type) {
    case ByTag:
        m_strategy = new TagSearchStrategy();
        m_ownsStrategy = true;
        break;
    case ByDate:
        m_strategy = new DateSearchStrategy();
        m_ownsStrategy = true;
        break;
    case ByText:
        m_strategy = new TextSearchStrategy();
        m_ownsStrategy = true;
        break;
    case ByMonth: {
        QDate date = QDate::fromString(additionalParam, "yyyy-MM");
        if (!date.isValid()) {
            date = QDate::currentDate();
        }
        m_strategy = new MonthFilterStrategy(date.month(), date.year());
        m_ownsStrategy = true;
        break;
    }
    }
}

QList<Entry> SearchManager::search(const QList<Entry>& entries, const QString& query)
{
    if (!m_strategy) {
        return entries;
    }
    
    return m_strategy->search(entries, query);
}

