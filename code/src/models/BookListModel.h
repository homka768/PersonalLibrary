#ifndef BOOKLISTMODEL_H
#define BOOKLISTMODEL_H

#include <QAbstractListModel>
#include <QVector>

#include "model/Book.h"

class BookListModel : public QAbstractListModel {
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        TitleRole,
        AuthorRole,
        GenreRole,
        YearRole,
        StatusRole,
        StatusTextRole,
        TagsTextRole
    };

    explicit BookListModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setBooks(const QVector<Book> &books);

private:
    QVector<Book> m_books;
};

#endif // BOOKLISTMODEL_H
