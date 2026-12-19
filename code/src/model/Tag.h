#ifndef TAG_H
#define TAG_H

#include <QJsonArray>
#include <QString>
#include <QVector>

class Tag {
public:
    Tag() = default;
    explicit Tag(const QString &name);

    QString name() const;
    void setName(const QString &name);
    bool isEmpty() const;

    bool matches(const QString &query) const;
    bool operator==(const Tag &other) const;

    static QVector<Tag> parseList(const QString &commaSeparated);
    static QString formatList(const QVector<Tag> &tags);
    static QJsonArray toJsonArray(const QVector<Tag> &tags);
    static QVector<Tag> fromJsonArray(const QJsonArray &array);

private:
    QString m_name;
};

#endif // TAG_H
