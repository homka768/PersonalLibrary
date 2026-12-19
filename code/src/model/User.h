#ifndef USER_H
#define USER_H

#include <QJsonObject>
#include <QString>
#include <QVector>
#include <memory>

#include "model/Book.h"
#include "patterns/LibraryComposite.h"

class User {
public:
    User();
    User(const QString &id, const QString &name);

    QString id() const;
    QString name() const;
    void setName(const QString &name);

    const QVector<Book> &books() const;
    QVector<Book> &books();

    int findBookIndex(const QString &bookId) const;
    const Book *findBook(const QString &bookId) const;
    Book *findBook(const QString &bookId);

    std::shared_ptr<BookCollection> rootCollection() const;
    void setRootCollection(const std::shared_ptr<BookCollection> &root);

    QJsonObject toJson() const;
    static User fromJson(const QJsonObject &obj, bool *ok = nullptr);

private:
    QString m_id;
    QString m_name;
    QVector<Book> m_books;
    std::shared_ptr<BookCollection> m_rootCollection;
};

#endif // USER_H
