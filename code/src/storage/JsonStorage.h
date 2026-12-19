#ifndef JSONSTORAGE_H
#define JSONSTORAGE_H

#include <QString>
#include <QVector>
#include <memory>

#include "model/User.h"

struct AppStateData {
    int activeProfileIndex = 0;
    int sortMode = 0;
    QVector<User> users;
};

struct ProfileImportData {
    QVector<Book> books;
    std::shared_ptr<BookCollection> collections;
};

class JsonStorage {
public:
    explicit JsonStorage(const QString &defaultFilePath = QString());

    QString filePath() const;
    void setFilePath(const QString &path);

    bool loadAppState(AppStateData &outState, QString *errorMessage = nullptr) const;
    bool saveAppState(const AppStateData &state, QString *errorMessage = nullptr) const;

    bool exportUserProfile(const User &user, const QString &targetFilePath, QString *errorMessage = nullptr) const;
    bool importUserProfile(const QString &sourceFilePath, ProfileImportData &outData, QString *errorMessage = nullptr) const;

private:
    static QString resolveDefaultPath();

    QString m_filePath;
};

#endif // JSONSTORAGE_H
