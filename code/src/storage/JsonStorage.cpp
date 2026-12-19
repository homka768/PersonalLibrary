#include "storage/JsonStorage.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QSaveFile>
#include <QStandardPaths>

JsonStorage::JsonStorage(const QString &defaultFilePath)
    : m_filePath(defaultFilePath.isEmpty() ? resolveDefaultPath() : defaultFilePath) {}

QString JsonStorage::filePath() const {
    return m_filePath;
}

void JsonStorage::setFilePath(const QString &path) {
    if (!path.trimmed().isEmpty()) {
        m_filePath = path.trimmed();
    }
}

QString JsonStorage::resolveDefaultPath() {
    const QString appDir = QCoreApplication::applicationDirPath();
    if (!appDir.isEmpty()) {
        const QFileInfo dirInfo(appDir);
        if (dirInfo.exists() && dirInfo.isWritable()) {
            return QDir(appDir).filePath(QStringLiteral("data.json"));
        }
    }

    const QString fallbackDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(fallbackDir);
    return QDir(fallbackDir).filePath(QStringLiteral("data.json"));
}

bool JsonStorage::loadAppState(AppStateData &outState, QString *errorMessage) const {
    QFile file(m_filePath);
    if (!file.exists()) {
        return false;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Не удалось открыть файл data.json для чтения.");
        }
        return false;
    }

    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
    file.close();

    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Файл data.json повреждён или имеет неверный формат.");
        }
        return false;
    }

    const QJsonObject root = doc.object();
    outState.activeProfileIndex = root.value(QStringLiteral("activeProfileIndex")).toInt(0);
    outState.sortMode = root.value(QStringLiteral("sortMode")).toInt(0);
    outState.users.clear();

    const QJsonArray usersArray = root.value(QStringLiteral("users")).toArray();
    for (const QJsonValue &val : usersArray) {
        if (!val.isObject()) {
            continue;
        }
        bool ok = false;
        User user = User::fromJson(val.toObject(), &ok);
        if (ok) {
            outState.users.append(user);
        }
    }

    return !outState.users.isEmpty();
}

bool JsonStorage::saveAppState(const AppStateData &state, QString *errorMessage) const {
    const QFileInfo info(m_filePath);
    QDir().mkpath(info.absolutePath());

    QJsonObject root;
    root.insert(QStringLiteral("version"), 1);
    root.insert(QStringLiteral("activeProfileIndex"), state.activeProfileIndex);
    root.insert(QStringLiteral("sortMode"), state.sortMode);

    QJsonArray usersArray;
    for (const User &user : state.users) {
        usersArray.append(user.toJson());
    }
    root.insert(QStringLiteral("users"), usersArray);

    QSaveFile file(m_filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Не удалось сохранить данные в файл data.json.");
        }
        return false;
    }

    const QJsonDocument doc(root);
    file.write(doc.toJson(QJsonDocument::Indented));
    if (!file.commit()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Ошибка записи файла data.json.");
        }
        return false;
    }
    return true;
}

bool JsonStorage::exportUserProfile(const User &user, const QString &targetFilePath, QString *errorMessage) const {
    const QString cleanedPath = targetFilePath.trimmed();
    if (cleanedPath.isEmpty()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Не указан путь к JSON-файлу для экспорта.");
        }
        return false;
    }

    QJsonObject root;
    root.insert(QStringLiteral("format"), QStringLiteral("PersonalLibraryExport"));
    root.insert(QStringLiteral("version"), 1);
    root.insert(QStringLiteral("profileName"), user.name());

    QJsonArray booksArray;
    for (const Book &book : user.books()) {
        booksArray.append(book.toJson());
    }
    root.insert(QStringLiteral("books"), booksArray);

    if (user.rootCollection()) {
        root.insert(QStringLiteral("collections"), user.rootCollection()->toJson());
    }

    QSaveFile file(cleanedPath);
    if (!file.open(QIODevice::WriteOnly)) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Не удалось открыть выбранный файл для записи.");
        }
        return false;
    }

    file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    if (!file.commit()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Не удалось завершить экспорт в JSON-файл.");
        }
        return false;
    }
    return true;
}

bool JsonStorage::importUserProfile(const QString &sourceFilePath, ProfileImportData &outData, QString *errorMessage) const {
    const QString cleanedPath = sourceFilePath.trimmed();
    if (cleanedPath.isEmpty()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Сначала выберите JSON-файл для импорта.");
        }
        return false;
    }

    QFile file(cleanedPath);
    if (!file.exists()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Указанный JSON-файл не найден.");
        }
        return false;
    }
    if (!file.open(QIODevice::ReadOnly)) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Не удалось открыть файл для чтения.");
        }
        return false;
    }

    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
    file.close();

    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Не удалось выполнить импорт. Проверьте JSON-файл.");
        }
        return false;
    }

    const QJsonObject root = doc.object();
    if (!root.contains(QStringLiteral("books")) || !root.value(QStringLiteral("books")).isArray()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Некорректная структура JSON-файла: отсутствует массив \"books\".");
        }
        return false;
    }

    outData.books.clear();
    outData.collections.reset();

    const QJsonArray booksArray = root.value(QStringLiteral("books")).toArray();
    for (const QJsonValue &val : booksArray) {
        if (!val.isObject()) {
            continue;
        }
        bool ok = false;
        Book book = Book::fromJson(val.toObject(), &ok);
        if (ok) {
            outData.books.append(book);
        }
    }

    if (root.contains(QStringLiteral("collections")) && root.value(QStringLiteral("collections")).isObject()) {
        bool colOk = false;
        auto col = BookCollection::fromJson(root.value(QStringLiteral("collections")).toObject(), &colOk);
        if (colOk && col) {
            outData.collections = col;
        }
    }

    return true;
}
