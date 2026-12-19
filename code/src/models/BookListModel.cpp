#include "models/BookListModel.h"

BookListModel::BookListModel(QObject *parent)
    : QAbstractListModel(parent) {}

int BookListModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid()) {
        return 0;
    }
    return m_books.size();
}

QVariant BookListModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= m_books.size()) {
        return QVariant();
    }

    const Book &book = m_books[index.row()];
    switch (role) {
    case IdRole:
        return book.id();
    case TitleRole:
        return book.title();
    case AuthorRole:
        return book.author();
    case GenreRole:
        return book.genre();
    case YearRole:
        return book.year();
    case StatusRole:
        return Status::toIndex(book.status());
    case StatusTextRole:
        return Status::toDisplayName(book.status());
    case TagsTextRole:
        return book.tagsText();
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> BookListModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[IdRole] = "bookId";
    roles[TitleRole] = "title";
    roles[AuthorRole] = "author";
    roles[GenreRole] = "genre";
    roles[YearRole] = "year";
    roles[StatusRole] = "statusIndex";
    roles[StatusTextRole] = "statusText";
    roles[TagsTextRole] = "tagsText";
    return roles;
}

void BookListModel::setBooks(const QVector<Book> &books) {
    beginResetModel();
    m_books = books;
    endResetModel();
}
