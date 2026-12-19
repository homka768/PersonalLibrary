#ifndef SORTSTRATEGY_H
#define SORTSTRATEGY_H

#include <QString>
#include <QVector>

#include "model/Book.h"

class ISortStrategy {
public:
    virtual ~ISortStrategy() = default;
    virtual void sort(QVector<Book> &books) const = 0;
    virtual QString name() const = 0;
};

class SortByYearStrategy : public ISortStrategy {
public:
    void sort(QVector<Book> &books) const override;
    QString name() const override;
};

class SortByAlphabetStrategy : public ISortStrategy {
public:
    void sort(QVector<Book> &books) const override;
    QString name() const override;
};

#endif // SORTSTRATEGY_H
