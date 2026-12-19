#ifndef BOOK_H
#define BOOK_H

#include <QJsonObject>
#include <QString>
#include <QVector>

#include "model/Status.h"
#include "model/Tag.h"

class Book {
public:
    Book();
    Book(const QString &id,
         const QString &title,
         const QString &author,
         const QString &genre,
         int year,
         ReadingStatus status,
         const QVector<Tag> &tags = {});

    QString id() const;
    void setId(const QString &id);

    QString title() const;
    void setTitle(const QString &title);

    QString author() const;
    void setAuthor(const QString &author);

    QString genre() const;
    void setGenre(const QString &genre);

    int year() const;
    void setYear(int year);

    ReadingStatus status() const;
    void setStatus(ReadingStatus status);

    QVector<Tag> tags() const;
    void setTags(const QVector<Tag> &tags);
    QString tagsText() const;

    bool isValid() const;
    bool matchesQuery(const QString &query) const;

    QJsonObject toJson() const;
    static Book fromJson(const QJsonObject &obj, bool *ok = nullptr);

private:
    QString m_id;
    QString m_title;
    QString m_author;
    QString m_genre;
    int m_year;
    ReadingStatus m_status;
    QVector<Tag> m_tags;
};

#endif // BOOK_H
