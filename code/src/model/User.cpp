#include "model/User.h"

#include <QJsonArray>
#include <QUuid>

User::User()
    : m_id(QUuid::createUuid().toString(QUuid::WithoutBraces))
    , m_rootCollection(BookCollection::createRoot()) {}

User::User(const QString &id, const QString &name)
    : m_id(id.isEmpty() ? QUuid::createUuid().toString(QUuid::WithoutBraces) : id)
    , m_name(name.trimmed())
    , m_rootCollection(BookCollection::createRoot()) {}

QString User::id() const {
    return m_id;
}

QString User::name() const {
    return m_name;
}

void User::setName(const QString &name) {
    m_name = name.trimmed();
}

const QVector<Book> &User::books() const {
    return m_books;
}

QVector<Book> &User::books() {
    return m_books;
}

int User::findBookIndex(const QString &bookId) const {
    for (int i = 0; i < m_books.size(); ++i) {
        if (m_books[i].id() == bookId) {
            return i;
        }
    }
    return -1;
}

const Book *User::findBook(const QString &bookId) const {
    const int idx = findBookIndex(bookId);
    return idx >= 0 ? &m_books[idx] : nullptr;
}

Book *User::findBook(const QString &bookId) {
    const int idx = findBookIndex(bookId);
    return idx >= 0 ? &m_books[idx] : nullptr;
}

std::shared_ptr<BookCollection> User::rootCollection() const {
    return m_rootCollection;
}

void User::setRootCollection(const std::shared_ptr<BookCollection> &root) {
    m_rootCollection = root ? root : BookCollection::createRoot();
}

QJsonObject User::toJson() const {
    QJsonObject obj;
    obj.insert(QStringLiteral("id"), m_id);
    obj.insert(QStringLiteral("name"), m_name);

    QJsonArray booksArray;
    for (const Book &book : m_books) {
        booksArray.append(book.toJson());
    }
    obj.insert(QStringLiteral("books"), booksArray);

    if (m_rootCollection) {
        obj.insert(QStringLiteral("collections"), m_rootCollection->toJson());
    }
    return obj;
}

User User::fromJson(const QJsonObject &obj, bool *ok) {
    if (ok) {
        *ok = false;
    }

    const QString id = obj.value(QStringLiteral("id")).toString().trimmed();
    const QString name = obj.value(QStringLiteral("name")).toString().trimmed();
    if (name.isEmpty()) {
        return User();
    }

    User user(id, name);
    const QJsonArray booksArray = obj.value(QStringLiteral("books")).toArray();
    for (const QJsonValue &val : booksArray) {
        if (!val.isObject()) {
            continue;
        }
        bool bookOk = false;
        Book book = Book::fromJson(val.toObject(), &bookOk);
        if (bookOk) {
            user.books().append(book);
        }
    }

    if (obj.contains(QStringLiteral("collections")) && obj.value(QStringLiteral("collections")).isObject()) {
        bool colOk = false;
        auto root = BookCollection::fromJson(obj.value(QStringLiteral("collections")).toObject(), &colOk);
        if (colOk && root) {
            user.setRootCollection(root);
        }
    }

    if (ok) {
        *ok = true;
    }
    return user;
}
