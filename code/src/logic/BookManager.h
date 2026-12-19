#ifndef BOOKMANAGER_H
#define BOOKMANAGER_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>
#include <QVector>
#include <memory>

#include "logic/ListManager.h"
#include "model/User.h"
#include "models/BookListModel.h"
#include "models/CollectionBooksModel.h"
#include "models/CollectionTreeModel.h"
#include "patterns/SortStrategy.h"
#include "storage/JsonStorage.h"

class BookManager : public QObject {
    Q_OBJECT

    Q_PROPERTY(QStringList profileNames READ profileNames CONSTANT)
    Q_PROPERTY(int currentProfileIndex READ currentProfileIndex WRITE setCurrentProfileIndex NOTIFY currentProfileIndexChanged)
    Q_PROPERTY(QString currentProfileName READ currentProfileName NOTIFY currentProfileIndexChanged)

    Q_PROPERTY(QString searchQuery READ searchQuery WRITE setSearchQuery NOTIFY searchQueryChanged)
    Q_PROPERTY(int sortMode READ sortMode WRITE setSortMode NOTIFY sortModeChanged)
    Q_PROPERTY(QStringList sortModes READ sortModes CONSTANT)
    Q_PROPERTY(int statusFilter READ statusFilter WRITE setStatusFilter NOTIFY statusFilterChanged)

    Q_PROPERTY(int totalCount READ totalCount NOTIFY countsChanged)
    Q_PROPERTY(int readingCount READ readingCount NOTIFY countsChanged)
    Q_PROPERTY(int readCount READ readCount NOTIFY countsChanged)
    Q_PROPERTY(int wantToReadCount READ wantToReadCount NOTIFY countsChanged)
    Q_PROPERTY(int filteredCount READ filteredCount NOTIFY countsChanged)

    Q_PROPERTY(QStringList genres READ genres CONSTANT)
    Q_PROPERTY(QStringList statuses READ statuses CONSTANT)
    Q_PROPERTY(QStringList knownAuthors READ knownAuthors NOTIFY knownAuthorsChanged)

    Q_PROPERTY(QString selectedCollectionId READ selectedCollectionId NOTIFY selectedCollectionChanged)
    Q_PROPERTY(QString selectedCollectionName READ selectedCollectionName NOTIFY selectedCollectionChanged)
    Q_PROPERTY(QString dataFilePath READ dataFilePath CONSTANT)

    Q_PROPERTY(QObject *bookModel READ bookModel CONSTANT)
    Q_PROPERTY(QObject *collectionTreeModel READ collectionTreeModel CONSTANT)
    Q_PROPERTY(QObject *collectionBooksModel READ collectionBooksModel CONSTANT)

public:
    explicit BookManager(QObject *parent = nullptr);
    ~BookManager() override;

    QStringList profileNames() const;
    int currentProfileIndex() const;
    void setCurrentProfileIndex(int index);
    QString currentProfileName() const;

    QString searchQuery() const;
    void setSearchQuery(const QString &query);

    int sortMode() const;
    void setSortMode(int mode);
    QStringList sortModes() const;

    int statusFilter() const;
    void setStatusFilter(int filter);

    int totalCount() const;
    int readingCount() const;
    int readCount() const;
    int wantToReadCount() const;
    int filteredCount() const;

    QStringList genres() const;
    QStringList statuses() const;
    QStringList knownAuthors() const;

    QString selectedCollectionId() const;
    QString selectedCollectionName() const;
    QString dataFilePath() const;

    QObject *bookModel();
    QObject *collectionTreeModel();
    QObject *collectionBooksModel();

    Q_INVOKABLE bool addBook(const QString &title,
                             const QString &author,
                             int year,
                             const QString &genre,
                             int statusIndex,
                             const QString &tagsText);

    Q_INVOKABLE bool updateBook(const QString &bookId,
                                const QString &title,
                                const QString &author,
                                int year,
                                const QString &genre,
                                int statusIndex,
                                const QString &tagsText);

    Q_INVOKABLE bool deleteBook(const QString &bookId);
    Q_INVOKABLE QVariantMap getBookById(const QString &bookId) const;
    Q_INVOKABLE void resetFilters();

    Q_INVOKABLE void selectCollection(const QString &collectionId);
    Q_INVOKABLE void toggleCollectionExpanded(const QString &collectionId);
    Q_INVOKABLE bool createSubcollection(const QString &parentId, const QString &name);
    Q_INVOKABLE bool moveBookToCollection(const QString &bookId, const QString &targetCollectionId);

    Q_INVOKABLE QVariantList allUserBooks() const;
    Q_INVOKABLE QVariantList allCollectionsFlat() const;

    Q_INVOKABLE QString browseJsonFile(bool saveMode) const;
    Q_INVOKABLE bool exportLibrary(const QString &filePath);
    Q_INVOKABLE bool importLibrary(const QString &filePath);

public slots:
    void saveAll();

signals:
    void currentProfileIndexChanged();
    void searchQueryChanged();
    void sortModeChanged();
    void statusFilterChanged();
    void countsChanged();
    void knownAuthorsChanged();
    void selectedCollectionChanged();
    void booksChanged();
    void statusMessage(const QString &text, bool isError);
    void operationError(const QString &title, const QString &message);

private:
    void initializeProfiles();
    void loadFromStorage();
    void updateSortStrategy();
    void refreshAllModels();
    void refreshCatalogModel();
    void refreshCollectionModels();
    void collectCollectionsFlatRecursive(const std::shared_ptr<BookCollection> &node,
                                         const QString &prefix,
                                         QVariantList &out) const;

    User &activeUser();
    const User &activeUser() const;

    QVector<User> m_users;
    int m_currentProfileIndex = 0;

    QString m_searchQuery;
    int m_sortMode = 0; // 0 = По году издания, 1 = По алфавиту
    int m_statusFilter = 0; // 0 = Все книги, 1 = Читаю, 2 = Прочитано, 3 = Хочу прочитать

    StatusCounts m_counts;
    int m_filteredCount = 0;

    QString m_selectedCollectionId;
    QString m_selectedCollectionName;

    ListManager m_listManager;
    JsonStorage m_storage;
    std::unique_ptr<ISortStrategy> m_sortStrategy;

    BookListModel m_bookModel;
    CollectionTreeModel m_collectionTreeModel;
    CollectionBooksModel m_collectionBooksModel;
};

#endif // BOOKMANAGER_H
