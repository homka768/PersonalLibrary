#include "model/Status.h"

QString Status::toDisplayName(ReadingStatus status) {
    switch (status) {
    case ReadingStatus::Reading:
        return QStringLiteral("Читаю");
    case ReadingStatus::Read:
        return QStringLiteral("Прочитано");
    case ReadingStatus::WantToRead:
        return QStringLiteral("Хочу прочитать");
    }
    return QStringLiteral("Хочу прочитать");
}

QString Status::toJsonKey(ReadingStatus status) {
    switch (status) {
    case ReadingStatus::Reading:
        return QStringLiteral("reading");
    case ReadingStatus::Read:
        return QStringLiteral("read");
    case ReadingStatus::WantToRead:
        return QStringLiteral("want_to_read");
    }
    return QStringLiteral("want_to_read");
}

ReadingStatus Status::fromJsonKey(const QString &key, bool *ok) {
    const QString normalized = key.trimmed().toLower();
    if (ok) {
        *ok = true;
    }

    if (normalized == QStringLiteral("reading") || normalized == QStringLiteral("читаю")) {
        return ReadingStatus::Reading;
    }
    if (normalized == QStringLiteral("read") || normalized == QStringLiteral("прочитано")) {
        return ReadingStatus::Read;
    }
    if (normalized == QStringLiteral("want_to_read")
        || normalized == QStringLiteral("хочу прочитать")
        || normalized == QStringLiteral("планирую прочитать")
        || normalized == QStringLiteral("в планах")) {
        return ReadingStatus::WantToRead;
    }

    if (ok) {
        *ok = false;
    }
    return ReadingStatus::WantToRead;
}

ReadingStatus Status::fromIndex(int index) {
    switch (index) {
    case 0:
        return ReadingStatus::Reading;
    case 1:
        return ReadingStatus::Read;
    case 2:
    default:
        return ReadingStatus::WantToRead;
    }
}

int Status::toIndex(ReadingStatus status) {
    return static_cast<int>(status);
}

QStringList Status::allDisplayNames() {
    return QStringList{
        QStringLiteral("Читаю"),
        QStringLiteral("Прочитано"),
        QStringLiteral("Хочу прочитать")
    };
}

QStringList Status::defaultGenres() {
    return QStringList{
        QStringLiteral("Роман"),
        QStringLiteral("Фантастика"),
        QStringLiteral("Антиутопия"),
        QStringLiteral("Учебная"),
        QStringLiteral("Научпоп"),
        QStringLiteral("Детектив"),
        QStringLiteral("Классика"),
        QStringLiteral("Другое")
    };
}
