#include "model/Book.h"

#include <QUuid>

Book::Book()
    : m_id(QUuid::createUuid().toString(QUuid::WithoutBraces))
    , m_year(2026)
    , m_status(ReadingStatus::WantToRead) {}

Book::Book(const QString &id,
           const QString &title,
           const QString &author,
           const QString &genre,
           int year,
           ReadingStatus status,
           const QVector<Tag> &tags)
    : m_id(id.isEmpty() ? QUuid::createUuid().toString(QUuid::WithoutBraces) : id)
    , m_title(title.trimmed())
    , m_author(author.trimmed())
    , m_genre(genre.trimmed())
    , m_year(year)
    , m_status(status)
    , m_tags(tags) {}

QString Book::id() const {
    return m_id;
}

void Book::setId(const QString &id) {
    m_id = id;
}

QString Book::title() const {
    return m_title;
}

void Book::setTitle(const QString &title) {
    m_title = title.trimmed();
}

QString Book::author() const {
    return m_author;
}

void Book::setAuthor(const QString &author) {
    m_author = author.trimmed();
}

QString Book::genre() const {
    return m_genre;
}

void Book::setGenre(const QString &genre) {
    m_genre = genre.trimmed();
}

int Book::year() const {
    return m_year;
}

void Book::setYear(int year) {
    m_year = year;
}

ReadingStatus Book::status() const {
    return m_status;
}

void Book::setStatus(ReadingStatus status) {
    m_status = status;
}

QVector<Tag> Book::tags() const {
    return m_tags;
}

void Book::setTags(const QVector<Tag> &tags) {
    m_tags = tags;
}

QString Book::tagsText() const {
    return Tag::formatList(m_tags);
}

bool Book::isValid() const {
    return !m_title.trimmed().isEmpty()
        && !m_author.trimmed().isEmpty()
        && !m_genre.trimmed().isEmpty()
        && m_year >= 1000 && m_year <= 2100;
}

bool Book::matchesQuery(const QString &query) const {
    const QString trimmed = query.trimmed();
    if (trimmed.isEmpty()) {
        return true;
    }

    if (m_title.contains(trimmed, Qt::CaseInsensitive)
        || m_author.contains(trimmed, Qt::CaseInsensitive)
        || m_genre.contains(trimmed, Qt::CaseInsensitive)
        || QString::number(m_year).contains(trimmed, Qt::CaseInsensitive)) {
        return true;
    }

    for (const Tag &tag : m_tags) {
        if (tag.matches(trimmed)) {
            return true;
        }
    }
    return false;
}

QJsonObject Book::toJson() const {
    QJsonObject obj;
    obj.insert(QStringLiteral("id"), m_id);
    obj.insert(QStringLiteral("title"), m_title);
    obj.insert(QStringLiteral("author"), m_author);
    obj.insert(QStringLiteral("genre"), m_genre);
    obj.insert(QStringLiteral("year"), m_year);
    obj.insert(QStringLiteral("status"), Status::toJsonKey(m_status));
    obj.insert(QStringLiteral("tags"), Tag::toJsonArray(m_tags));
    return obj;
}

Book Book::fromJson(const QJsonObject &obj, bool *ok) {
    if (ok) {
        *ok = false;
    }

    if (!obj.contains(QStringLiteral("title")) || !obj.contains(QStringLiteral("author"))) {
        return Book();
    }

    const QString id = obj.value(QStringLiteral("id")).toString().trimmed();
    const QString title = obj.value(QStringLiteral("title")).toString().trimmed();
    const QString author = obj.value(QStringLiteral("author")).toString().trimmed();
    const QString genre = obj.value(QStringLiteral("genre")).toString(QStringLiteral("Другое")).trimmed();
    const int year = obj.value(QStringLiteral("year")).toInt(2026);
    const ReadingStatus status = Status::fromJsonKey(obj.value(QStringLiteral("status")).toString());
    const QVector<Tag> tags = Tag::fromJsonArray(obj.value(QStringLiteral("tags")).toArray());

    Book book(id, title, author, genre.isEmpty() ? QStringLiteral("Другое") : genre, year, status, tags);
    if (!book.isValid()) {
        return Book();
    }

    if (ok) {
        *ok = true;
    }
    return book;
}
