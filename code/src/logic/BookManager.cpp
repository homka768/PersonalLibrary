#include "logic/BookManager.h"

#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QHash>
#include <QSet>
#include <QtGlobal>
#include <QUuid>

BookManager::BookManager(QObject *parent)
    : QObject(parent) {
    initializeProfiles();
    loadFromStorage();
    updateSortStrategy();

    const auto root = activeUser().rootCollection();
    if (root) {
        m_selectedCollectionId = root->id();
        m_selectedCollectionName = root->name();
    }

    refreshAllModels();
}

BookManager::~BookManager() {
    saveAll();
}

void BookManager::initializeProfiles() {
    m_users.clear();
    m_users.append(User(QStringLiteral("profile_1"), QStringLiteral("Иван Иванов")));
    m_users.append(User(QStringLiteral("profile_2"), QStringLiteral("Анна Смирнова")));
    m_users.append(User(QStringLiteral("profile_3"), QStringLiteral("Дмитрий Соколов")));
    m_currentProfileIndex = 0;
}

void BookManager::loadFromStorage() {
    AppStateData loaded;
    if (m_storage.loadAppState(loaded) && !loaded.users.isEmpty()) {
        m_users = loaded.users;
        // Гарантируем наличие 3 профилей даже при ручном редактировании data.json
        if (m_users.size() < 3) {
            const QStringList fallbackNames{
                QStringLiteral("Иван Иванов"),
                QStringLiteral("Анна Смирнова"),
                QStringLiteral("Дмитрий Соколов")
            };
            for (int i = m_users.size(); i < 3; ++i) {
                m_users.append(User(QStringLiteral("profile_%1").arg(i + 1), fallbackNames[i]));
            }
        }
        m_currentProfileIndex = qBound(0, loaded.activeProfileIndex, m_users.size() - 1);
        m_sortMode = (loaded.sortMode == 1) ? 1 : 0;
    }
}

void BookManager::saveAll() {
    AppStateData state;
    state.activeProfileIndex = m_currentProfileIndex;
    state.sortMode = m_sortMode;
    state.users = m_users;
    m_storage.saveAppState(state);
}

QStringList BookManager::profileNames() const {
    QStringList names;
    names.reserve(m_users.size());
    for (const User &user : m_users) {
        names.append(user.name());
    }
    return names;
}

int BookManager::currentProfileIndex() const {
    return m_currentProfileIndex;
}

void BookManager::setCurrentProfileIndex(int index) {
    if (index < 0 || index >= m_users.size() || index == m_currentProfileIndex) {
        return;
    }
    m_currentProfileIndex = index;
    m_searchQuery.clear();
    m_statusFilter = 0;

    const auto root = activeUser().rootCollection();
    m_selectedCollectionId = root ? root->id() : QString();
    m_selectedCollectionName = root ? root->name() : QString();

    emit currentProfileIndexChanged();
    emit searchQueryChanged();
    emit statusFilterChanged();
    emit selectedCollectionChanged();

    refreshAllModels();
    saveAll();
    emit statusMessage(QStringLiteral("Профиль переключён: %1").arg(activeUser().name()), false);
}

QString BookManager::currentProfileName() const {
    return activeUser().name();
}

QString BookManager::searchQuery() const {
    return m_searchQuery;
}

void BookManager::setSearchQuery(const QString &query) {
    if (m_searchQuery == query) {
        return;
    }
    m_searchQuery = query;
    emit searchQueryChanged();
    refreshCatalogModel();
}

int BookManager::sortMode() const {
    return m_sortMode;
}

void BookManager::setSortMode(int mode) {
    const int normalized = (mode == 1) ? 1 : 0;
    if (m_sortMode == normalized) {
        return;
    }
    m_sortMode = normalized;
    updateSortStrategy();
    emit sortModeChanged();
    refreshCatalogModel();
    saveAll();
}

QStringList BookManager::sortModes() const {
    return QStringList{
        QStringLiteral("По году издания"),
        QStringLiteral("По алфавиту")
    };
}

int BookManager::statusFilter() const {
    return m_statusFilter;
}

void BookManager::setStatusFilter(int filter) {
    const int normalized = qBound(0, filter, 3);
    if (m_statusFilter == normalized) {
        return;
    }
    m_statusFilter = normalized;
    emit statusFilterChanged();
    refreshCatalogModel();
}

int BookManager::totalCount() const {
    return m_counts.total;
}

int BookManager::readingCount() const {
    return m_counts.reading;
}

int BookManager::readCount() const {
    return m_counts.read;
}

int BookManager::wantToReadCount() const {
    return m_counts.wantToRead;
}

int BookManager::filteredCount() const {
    return m_filteredCount;
}

QStringList BookManager::genres() const {
    return Status::defaultGenres();
}

QStringList BookManager::statuses() const {
    return Status::allDisplayNames();
}

QStringList BookManager::knownAuthors() const {
    QSet<QString> unique;
    QStringList list;
    for (const Book &book : activeUser().books()) {
        const QString author = book.author().trimmed();
        const QString key = author.toLower();
        if (!author.isEmpty() && !unique.contains(key)) {
            unique.insert(key);
            list.append(author);
        }
    }
    list.sort(Qt::CaseInsensitive);
    return list;
}

QString BookManager::selectedCollectionId() const {
    return m_selectedCollectionId;
}

QString BookManager::selectedCollectionName() const {
    return m_selectedCollectionName;
}

QString BookManager::dataFilePath() const {
    return m_storage.filePath();
}

QObject *BookManager::bookModel() {
    return &m_bookModel;
}

QObject *BookManager::collectionTreeModel() {
    return &m_collectionTreeModel;
}

QObject *BookManager::collectionBooksModel() {
    return &m_collectionBooksModel;
}

bool BookManager::addBook(const QString &title,
                          const QString &author,
                          int year,
                          const QString &genre,
                          int statusIndex,
                          const QString &tagsText) {
    Book book(QString(),
              title,
              author,
              genre.trimmed().isEmpty() ? QStringLiteral("Роман") : genre.trimmed(),
              year,
              Status::fromIndex(statusIndex),
              Tag::parseList(tagsText));

    if (!book.isValid()) {
        emit statusMessage(QStringLiteral("Заполните корректно обязательные поля книги"), true);
        return false;
    }

    User &user = activeUser();
    user.books().append(book);
    if (user.rootCollection()) {
        user.rootCollection()->addBookLeaf(book.id(), book.title());
    }

    saveAll();
    refreshAllModels();
    emit booksChanged();
    emit statusMessage(QStringLiteral("Книга «%1» добавлена в библиотеку").arg(book.title()), false);
    return true;
}

bool BookManager::updateBook(const QString &bookId,
                             const QString &title,
                             const QString &author,
                             int year,
                             const QString &genre,
                             int statusIndex,
                             const QString &tagsText) {
    User &user = activeUser();
    Book *existing = user.findBook(bookId);
    if (!existing) {
        emit statusMessage(QStringLiteral("Книга не найдена"), true);
        return false;
    }

    const ReadingStatus oldStatus = existing->status();
    const ReadingStatus newStatus = Status::fromIndex(statusIndex);

    Book updated(bookId,
                 title,
                 author,
                 genre.trimmed().isEmpty() ? QStringLiteral("Роман") : genre.trimmed(),
                 year,
                 newStatus,
                 Tag::parseList(tagsText));

    if (!updated.isValid()) {
        emit statusMessage(QStringLiteral("Проверьте корректность введённых данных"), true);
        return false;
    }

    *existing = updated;
    if (user.rootCollection()) {
        user.rootCollection()->updateBookTitleRecursively(bookId, updated.title());
    }

    saveAll();
    refreshAllModels();
    emit booksChanged();

    if (oldStatus != newStatus) {
        emit statusMessage(QStringLiteral("Статус обновлён: «%1»").arg(Status::toDisplayName(newStatus)), false);
    } else {
        emit statusMessage(QStringLiteral("Книга «%1» обновлена").arg(updated.title()), false);
    }
    return true;
}

bool BookManager::deleteBook(const QString &bookId) {
    User &user = activeUser();
    const int idx = user.findBookIndex(bookId);
    if (idx < 0) {
        return false;
    }

    const QString removedTitle = user.books()[idx].title();
    user.books().removeAt(idx);
    if (user.rootCollection()) {
        user.rootCollection()->removeBookRecursively(bookId);
    }

    saveAll();
    refreshAllModels();
    emit booksChanged();
    emit statusMessage(QStringLiteral("Книга «%1» удалена").arg(removedTitle), false);
    return true;
}

QVariantMap BookManager::getBookById(const QString &bookId) const {
    QVariantMap map;
    const Book *book = activeUser().findBook(bookId);
    if (!book) {
        return map;
    }
    map.insert(QStringLiteral("bookId"), book->id());
    map.insert(QStringLiteral("title"), book->title());
    map.insert(QStringLiteral("author"), book->author());
    map.insert(QStringLiteral("genre"), book->genre());
    map.insert(QStringLiteral("year"), book->year());
    map.insert(QStringLiteral("statusIndex"), Status::toIndex(book->status()));
    map.insert(QStringLiteral("tagsText"), book->tagsText());
    return map;
}

void BookManager::resetFilters() {
    const bool hadSearch = !m_searchQuery.isEmpty();
    const bool hadStatus = (m_statusFilter != 0);

    m_searchQuery.clear();
    m_statusFilter = 0;

    if (hadSearch) {
        emit searchQueryChanged();
    }
    if (hadStatus) {
        emit statusFilterChanged();
    }

    refreshCatalogModel();
    if (hadSearch || hadStatus) {
        emit statusMessage(QStringLiteral("Фильтры и поиск сброшены"), false);
    }
}

void BookManager::selectCollection(const QString &collectionId) {
    const auto root = activeUser().rootCollection();
    if (!root) {
        return;
    }
    auto target = root->findCollectionById(collectionId);
    if (!target) {
        target = root;
    }

    m_selectedCollectionId = target->id();
    m_selectedCollectionName = target->name();
    emit selectedCollectionChanged();
    refreshCollectionModels();
}

void BookManager::toggleCollectionExpanded(const QString &collectionId) {
    m_collectionTreeModel.toggleExpanded(collectionId);
}

bool BookManager::createSubcollection(const QString &parentId, const QString &name) {
    const QString trimmed = name.trimmed();
    if (trimmed.isEmpty()) {
        emit statusMessage(QStringLiteral("Введите название новой подпапки"), true);
        return false;
    }

    const auto root = activeUser().rootCollection();
    if (!root) {
        return false;
    }

    auto parent = root->findCollectionById(parentId);
    if (!parent) {
        parent = root;
    }

    auto created = parent->addSubcollection(trimmed);
    if (!created) {
        emit statusMessage(QStringLiteral("Подпапка «%1» уже существует").arg(trimmed), true);
        return false;
    }

    m_collectionTreeModel.ensureExpanded(parent->id());
    m_selectedCollectionId = created->id();
    m_selectedCollectionName = created->name();
    emit selectedCollectionChanged();

    saveAll();
    refreshCollectionModels();
    emit statusMessage(QStringLiteral("Создана коллекция «%1»").arg(created->name()), false);
    return true;
}

bool BookManager::moveBookToCollection(const QString &bookId, const QString &targetCollectionId) {
    User &user = activeUser();
    const Book *book = user.findBook(bookId);
    const auto root = user.rootCollection();
    if (!book || !root) {
        return false;
    }

    auto target = root->findCollectionById(targetCollectionId);
    if (!target) {
        emit statusMessage(QStringLiteral("Целевая коллекция не найдена"), true);
        return false;
    }

    root->removeBookRecursively(bookId);
    target->addBookLeaf(bookId, book->title());

    saveAll();
    refreshCollectionModels();
    emit statusMessage(QStringLiteral("Книга «%1» перемещена в «%2»").arg(book->title(), target->name()), false);
    return true;
}

QVariantList BookManager::allUserBooks() const {
    QVariantList list;
    const QVector<Book> &books = activeUser().books();
    for (const Book &book : books) {
        QVariantMap item;
        item.insert(QStringLiteral("bookId"), book.id());
        item.insert(QStringLiteral("title"), book.title());
        item.insert(QStringLiteral("author"), book.author());
        item.insert(QStringLiteral("label"), QStringLiteral("%1 — %2").arg(book.title(), book.author()));
        list.append(item);
    }
    return list;
}

QVariantList BookManager::allCollectionsFlat() const {
    QVariantList list;
    const auto root = activeUser().rootCollection();
    if (root) {
        collectCollectionsFlatRecursive(root, QString(), list);
    }
    return list;
}

void BookManager::collectCollectionsFlatRecursive(const std::shared_ptr<BookCollection> &node,
                                                  const QString &prefix,
                                                  QVariantList &out) const {
    if (!node) {
        return;
    }
    const QString path = prefix.isEmpty() ? node->name() : (prefix + QStringLiteral(" / ") + node->name());
    QVariantMap item;
    item.insert(QStringLiteral("collectionId"), node->id());
    item.insert(QStringLiteral("name"), node->name());
    item.insert(QStringLiteral("label"), path);
    out.append(item);

    for (const auto &sub : node->subcollections()) {
        collectCollectionsFlatRecursive(sub, path, out);
    }
}

QString BookManager::browseJsonFile(bool saveMode) const {
    const QString startDir = QFileInfo(m_storage.filePath()).absolutePath();
    const QString filter = QStringLiteral("JSON файлы (*.json);;Все файлы (*.*)");
    if (saveMode) {
        const QString defaultFile = QDir(startDir).filePath(QStringLiteral("library_export.json"));
        return QFileDialog::getSaveFileName(nullptr,
                                            QStringLiteral("Выберите файл для экспорта библиотеки"),
                                            defaultFile,
                                            filter);
    }
    return QFileDialog::getOpenFileName(nullptr,
                                        QStringLiteral("Выберите JSON-файл библиотеки"),
                                        startDir,
                                        filter);
}

bool BookManager::exportLibrary(const QString &filePath) {
    QString err;
    if (!m_storage.exportUserProfile(activeUser(), filePath, &err)) {
        emit operationError(QStringLiteral("Ошибка операции"), err);
        emit statusMessage(err, true);
        return false;
    }
    emit statusMessage(QStringLiteral("Библиотека экспортирована в JSON"), false);
    return true;
}

bool BookManager::importLibrary(const QString &filePath) {
    ProfileImportData imported;
    QString err;
    if (!m_storage.importUserProfile(filePath, imported, &err)) {
        emit operationError(QStringLiteral("Ошибка операции"), err);
        emit statusMessage(err, true);
        return false;
    }

    User &user = activeUser();
    QHash<QString, QString> idMap;
    QVector<Book> newlyAdded;

    for (const Book &impBook : imported.books) {
        QString existingId;
        for (const Book &cur : user.books()) {
            if (cur.title().compare(impBook.title(), Qt::CaseInsensitive) == 0
                && cur.author().compare(impBook.author(), Qt::CaseInsensitive) == 0
                && cur.year() == impBook.year()) {
                existingId = cur.id();
                break;
            }
        }

        if (!existingId.isEmpty()) {
            idMap.insert(impBook.id(), existingId);
        } else {
            Book copy = impBook;
            if (copy.id().isEmpty() || user.findBook(copy.id()) != nullptr) {
                copy.setId(QUuid::createUuid().toString(QUuid::WithoutBraces));
            }
            idMap.insert(impBook.id(), copy.id());
            user.books().append(copy);
            newlyAdded.append(copy);
        }
    }

    auto root = user.rootCollection();
    if (!root) {
        root = BookCollection::createRoot();
        user.setRootCollection(root);
    }

    if (imported.collections) {
        root->mergeFrom(*imported.collections, idMap);
    }

    QSet<QString> placedIds;
    root->collectBookIds(placedIds);
    for (const Book &added : newlyAdded) {
        if (!placedIds.contains(added.id())) {
            root->addBookLeaf(added.id(), added.title());
        }
    }

    saveAll();
    refreshAllModels();
    emit booksChanged();
    emit statusMessage(QStringLiteral("Импорт завершён: добавлено книг — %1").arg(newlyAdded.size()), false);
    return true;
}

void BookManager::updateSortStrategy() {
    if (m_sortMode == 1) {
        m_sortStrategy = std::make_unique<SortByAlphabetStrategy>();
    } else {
        m_sortStrategy = std::make_unique<SortByYearStrategy>();
    }
}

void BookManager::refreshAllModels() {
    refreshCatalogModel();
    m_collectionTreeModel.setRootCollection(activeUser().rootCollection());
    refreshCollectionModels();
    emit knownAuthorsChanged();
}

void BookManager::refreshCatalogModel() {
    const QVector<Book> &allBooks = activeUser().books();
    m_counts = m_listManager.calculateCounts(allBooks);

    const QVector<Book> visible = m_listManager.buildVisibleList(
        allBooks,
        static_cast<ListManager::StatusFilter>(m_statusFilter),
        m_searchQuery,
        m_sortStrategy.get());

    m_filteredCount = visible.size();
    m_bookModel.setBooks(visible);
    emit countsChanged();
}

void BookManager::refreshCollectionModels() {
    const auto root = activeUser().rootCollection();
    if (!root) {
        m_collectionBooksModel.setBooks({});
        return;
    }

    m_collectionTreeModel.rebuild();

    auto selected = root->findCollectionById(m_selectedCollectionId);
    if (!selected) {
        selected = root;
        m_selectedCollectionId = root->id();
        m_selectedCollectionName = root->name();
        emit selectedCollectionChanged();
    }

    const QVector<QString> directIds = selected->directBookIds();
    QVector<Book> colBooks;
    colBooks.reserve(directIds.size());
    for (const QString &bid : directIds) {
        const Book *book = activeUser().findBook(bid);
        if (book) {
            colBooks.append(*book);
        }
    }
    m_collectionBooksModel.setBooks(colBooks);
}

User &BookManager::activeUser() {
    return m_users[m_currentProfileIndex];
}

const User &BookManager::activeUser() const {
    return m_users[m_currentProfileIndex];
}
