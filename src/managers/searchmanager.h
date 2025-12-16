#ifndef SEARCHMANAGER_H
#define SEARCHMANAGER_H

#include <QList>
#include <QString>
#include "models/entry.h"

class SearchStrategy
{
public:
    virtual ~SearchStrategy() = default;
    virtual QList<Entry> search(const QList<Entry>& entries, const QString& query) = 0;
};

class TagSearchStrategy : public SearchStrategy
{
public:
    QList<Entry> search(const QList<Entry>& entries, const QString& query) override;
};

class DateSearchStrategy : public SearchStrategy
{
public:
    QList<Entry> search(const QList<Entry>& entries, const QString& query) override;
};

class TextSearchStrategy : public SearchStrategy
{
public:
    QList<Entry> search(const QList<Entry>& entries, const QString& query) override;
};

class MonthFilterStrategy : public SearchStrategy
{
public:
    MonthFilterStrategy(int month, int year);
    QList<Entry> search(const QList<Entry>& entries, const QString& query) override;

private:
    int m_month;
    int m_year;
};

class SearchManager
{
public:
    enum SearchType {
        ByTag,
        ByDate,
        ByText,
        ByMonth
    };

    SearchManager();
    ~SearchManager();

    void setStrategy(SearchType type, const QString& additionalParam = QString());
    QList<Entry> search(const QList<Entry>& entries, const QString& query);

private:
    SearchStrategy* m_strategy;
    bool m_ownsStrategy;
};

#endif

