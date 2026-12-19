#include "logic/ListManager.h"

QVector<Book> ListManager::buildVisibleList(const QVector<Book> &source,
                                            StatusFilter filter,
                                            const QString &searchQuery,
                                            const ISortStrategy *sortStrategy) const {
    QVector<Book> result;
    result.reserve(source.size());

    for (const Book &book : source) {
        bool statusMatches = true;
        switch (filter) {
        case Reading:
            statusMatches = (book.status() == ReadingStatus::Reading);
            break;
        case Read:
            statusMatches = (book.status() == ReadingStatus::Read);
            break;
        case WantToRead:
            statusMatches = (book.status() == ReadingStatus::WantToRead);
            break;
        case All:
        default:
            statusMatches = true;
            break;
        }

        if (statusMatches && book.matchesQuery(searchQuery)) {
            result.append(book);
        }
    }

    if (sortStrategy) {
        sortStrategy->sort(result);
    }

    return result;
}

StatusCounts ListManager::calculateCounts(const QVector<Book> &source) const {
    StatusCounts counts;
    counts.total = source.size();
    for (const Book &book : source) {
        switch (book.status()) {
        case ReadingStatus::Reading:
            ++counts.reading;
            break;
        case ReadingStatus::Read:
            ++counts.read;
            break;
        case ReadingStatus::WantToRead:
            ++counts.wantToRead;
            break;
        }
    }
    return counts;
}
