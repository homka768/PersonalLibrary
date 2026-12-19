#include "patterns/SortStrategy.h"

#include <algorithm>

void SortByYearStrategy::sort(QVector<Book> &books) const {
    std::stable_sort(books.begin(), books.end(), [](const Book &a, const Book &b) {
        if (a.year() != b.year()) {
            return a.year() < b.year();
        }
        const int cmpTitle = QString::localeAwareCompare(a.title().toLower(), b.title().toLower());
        if (cmpTitle != 0) {
            return cmpTitle < 0;
        }
        return QString::localeAwareCompare(a.author().toLower(), b.author().toLower()) < 0;
    });
}

QString SortByYearStrategy::name() const {
    return QStringLiteral("По году издания");
}

void SortByAlphabetStrategy::sort(QVector<Book> &books) const {
    std::stable_sort(books.begin(), books.end(), [](const Book &a, const Book &b) {
        const int cmpTitle = QString::localeAwareCompare(a.title().toLower(), b.title().toLower());
        if (cmpTitle != 0) {
            return cmpTitle < 0;
        }
        const int cmpAuthor = QString::localeAwareCompare(a.author().toLower(), b.author().toLower());
        if (cmpAuthor != 0) {
            return cmpAuthor < 0;
        }
        return a.year() < b.year();
    });
}

QString SortByAlphabetStrategy::name() const {
    return QStringLiteral("По алфавиту");
}
