#include "model/Tag.h"

#include <QStringList>

Tag::Tag(const QString &name)
    : m_name(name.trimmed()) {}

QString Tag::name() const {
    return m_name;
}

void Tag::setName(const QString &name) {
    m_name = name.trimmed();
}

bool Tag::isEmpty() const {
    return m_name.isEmpty();
}

bool Tag::matches(const QString &query) const {
    return m_name.contains(query, Qt::CaseInsensitive);
}

bool Tag::operator==(const Tag &other) const {
    return m_name.compare(other.m_name, Qt::CaseInsensitive) == 0;
}

QVector<Tag> Tag::parseList(const QString &commaSeparated) {
    QVector<Tag> result;
    const QStringList parts = commaSeparated.split(QLatin1Char(','), QString::SkipEmptyParts);
    for (const QString &raw : parts) {
        const Tag tag(raw);
        if (!tag.isEmpty() && !result.contains(tag)) {
            result.append(tag);
        }
    }
    return result;
}

QString Tag::formatList(const QVector<Tag> &tags) {
    QStringList names;
    names.reserve(tags.size());
    for (const Tag &tag : tags) {
        if (!tag.isEmpty()) {
            names.append(tag.name());
        }
    }
    return names.join(QStringLiteral(", "));
}

QJsonArray Tag::toJsonArray(const QVector<Tag> &tags) {
    QJsonArray array;
    for (const Tag &tag : tags) {
        if (!tag.isEmpty()) {
            array.append(tag.name());
        }
    }
    return array;
}

QVector<Tag> Tag::fromJsonArray(const QJsonArray &array) {
    QVector<Tag> result;
    for (const QJsonValue &val : array) {
        if (val.isString()) {
            const Tag tag(val.toString());
            if (!tag.isEmpty() && !result.contains(tag)) {
                result.append(tag);
            }
        }
    }
    return result;
}
