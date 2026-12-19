#ifndef LISTMANAGER_H
#define LISTMANAGER_H

#include <QString>
#include <QVector>

#include "model/Book.h"
#include "patterns/SortStrategy.h"

struct StatusCounts {
    int total = 0;
    int reading = 0;
    int read = 0;
    int wantToRead = 0;
};

class ListManager {
public:
    enum StatusFilter {
        All = 0,
        Reading = 1,
        Read = 2,
        WantToRead = 3
    };

    QVector<Book> buildVisibleList(const QVector<Book> &source,
                                   StatusFilter filter,
                                   const QString &searchQuery,
                                   const ISortStrategy *sortStrategy) const;

    StatusCounts calculateCounts(const QVector<Book> &source) const;
};

#endif // LISTMANAGER_H
