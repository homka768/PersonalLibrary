#ifndef COLLECTIONBOOKSMODEL_H
#define COLLECTIONBOOKSMODEL_H

#include <QAbstractListModel>
#include <QVector>

#include "model/Book.h"

class CollectionBooksModel : public QAbstractListModel {
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        TitleRole,
        AuthorRole,
        GenreRole,
        YearRole,
        StatusTextRole
    };

    explicit CollectionBooksModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setBooks(const QVector<Book> &books);

private:
    QVector<Book> m_books;
};

#endif // COLLECTIONBOOKSMODEL_H
