#ifndef STATUS_H
#define STATUS_H

#include <QString>
#include <QStringList>

enum class ReadingStatus {
    Reading = 0,
    Read = 1,
    WantToRead = 2
};

class Status {
public:
    static QString toDisplayName(ReadingStatus status);
    static QString toJsonKey(ReadingStatus status);
    static ReadingStatus fromJsonKey(const QString &key, bool *ok = nullptr);
    static ReadingStatus fromIndex(int index);
    static int toIndex(ReadingStatus status);

    static QStringList allDisplayNames();
    static QStringList defaultGenres();
};

#endif // STATUS_H
