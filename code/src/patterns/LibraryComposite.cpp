#include "patterns/LibraryComposite.h"

#include <QJsonArray>
#include <QUuid>

BookLeaf::BookLeaf(const QString &bookId, const QString &title)
    : m_bookId(bookId)
    , m_title(title) {}

QString BookLeaf::id() const {
    return m_bookId;
}

QString BookLeaf::name() const {
    return m_title;
}

bool BookLeaf::isComposite() const {
    return false;
}

int BookLeaf::bookCount() const {
    return 1;
}

void BookLeaf::collectBookIds(QSet<QString> &outIds) const {
    if (!m_bookId.isEmpty()) {
        outIds.insert(m_bookId);
    }
}

QJsonObject BookLeaf::toJson() const {
    QJsonObject obj;
    obj.insert(QStringLiteral("type"), QStringLiteral("book"));
    obj.insert(QStringLiteral("bookId"), m_bookId);
    return obj;
}

QString BookLeaf::bookId() const {
    return m_bookId;
}

void BookLeaf::setTitle(const QString &title) {
    m_title = title;
}

BookCollection::BookCollection(const QString &name, const QString &id)
    : m_id(id.isEmpty() ? QUuid::createUuid().toString(QUuid::WithoutBraces) : id)
    , m_name(name.trimmed()) {}

QString BookCollection::id() const {
    return m_id;
}

QString BookCollection::name() const {
    return m_name;
}

void BookCollection::setName(const QString &name) {
    m_name = name.trimmed();
}

bool BookCollection::isComposite() const {
    return true;
}

int BookCollection::bookCount() const {
    QSet<QString> uniqueIds;
    collectBookIds(uniqueIds);
    return uniqueIds.size();
}

void BookCollection::collectBookIds(QSet<QString> &outIds) const {
    for (const auto &child : m_children) {
        if (child) {
            child->collectBookIds(outIds);
        }
    }
}

QJsonObject BookCollection::toJson() const {
    QJsonObject obj;
    obj.insert(QStringLiteral("type"), QStringLiteral("collection"));
    obj.insert(QStringLiteral("id"), m_id);
    obj.insert(QStringLiteral("name"), m_name);

    QJsonArray childrenArray;
    for (const auto &child : m_children) {
        if (child) {
            childrenArray.append(child->toJson());
        }
    }
    obj.insert(QStringLiteral("children"), childrenArray);
    return obj;
}

const QVector<std::shared_ptr<LibraryComponent>> &BookCollection::children() const {
    return m_children;
}

QVector<std::shared_ptr<BookCollection>> BookCollection::subcollections() const {
    QVector<std::shared_ptr<BookCollection>> result;
    for (const auto &child : m_children) {
        if (child && child->isComposite()) {
            auto sub = std::dynamic_pointer_cast<BookCollection>(child);
            if (sub) {
                result.append(sub);
            }
        }
    }
    return result;
}

QVector<QString> BookCollection::directBookIds() const {
    QVector<QString> ids;
    for (const auto &child : m_children) {
        if (child && !child->isComposite()) {
            auto leaf = std::dynamic_pointer_cast<BookLeaf>(child);
            if (leaf && !leaf->bookId().isEmpty()) {
                ids.append(leaf->bookId());
            }
        }
    }
    return ids;
}

bool BookCollection::hasSubcollections() const {
    for (const auto &child : m_children) {
        if (child && child->isComposite()) {
            return true;
        }
    }
    return false;
}

bool BookCollection::containsBookDirect(const QString &bookId) const {
    for (const auto &child : m_children) {
        if (child && !child->isComposite() && child->id() == bookId) {
            return true;
        }
    }
    return false;
}

std::shared_ptr<BookCollection> BookCollection::addSubcollection(const QString &name) {
    const QString trimmed = name.trimmed();
    if (trimmed.isEmpty()) {
        return nullptr;
    }
    if (findSubcollectionByName(trimmed)) {
        return nullptr;
    }
    auto sub = std::make_shared<BookCollection>(trimmed);
    m_children.append(sub);
    return sub;
}

void BookCollection::addChild(const std::shared_ptr<LibraryComponent> &child) {
    if (child) {
        m_children.append(child);
    }
}

bool BookCollection::addBookLeaf(const QString &bookId, const QString &title) {
    if (bookId.isEmpty() || containsBookDirect(bookId)) {
        return false;
    }
    m_children.append(std::make_shared<BookLeaf>(bookId, title));
    return true;
}

bool BookCollection::removeBookLeaf(const QString &bookId) {
    for (int i = 0; i < m_children.size(); ++i) {
        if (m_children[i] && !m_children[i]->isComposite() && m_children[i]->id() == bookId) {
            m_children.removeAt(i);
            return true;
        }
    }
    return false;
}

void BookCollection::removeBookRecursively(const QString &bookId) {
    removeBookLeaf(bookId);
    for (const auto &child : m_children) {
        if (child && child->isComposite()) {
            auto sub = std::dynamic_pointer_cast<BookCollection>(child);
            if (sub) {
                sub->removeBookRecursively(bookId);
            }
        }
    }
}

void BookCollection::updateBookTitleRecursively(const QString &bookId, const QString &title) {
    for (const auto &child : m_children) {
        if (!child) {
            continue;
        }
        if (child->isComposite()) {
            auto sub = std::dynamic_pointer_cast<BookCollection>(child);
            if (sub) {
                sub->updateBookTitleRecursively(bookId, title);
            }
        } else {
            auto leaf = std::dynamic_pointer_cast<BookLeaf>(child);
            if (leaf && leaf->bookId() == bookId) {
                leaf->setTitle(title);
            }
        }
    }
}

std::shared_ptr<BookCollection> BookCollection::findCollectionById(const QString &collectionId) {
    if (m_id == collectionId) {
        return shared_from_this();
    }
    for (const auto &child : m_children) {
        if (child && child->isComposite()) {
            auto sub = std::dynamic_pointer_cast<BookCollection>(child);
            if (sub) {
                auto found = sub->findCollectionById(collectionId);
                if (found) {
                    return found;
                }
            }
        }
    }
    return nullptr;
}

std::shared_ptr<BookCollection> BookCollection::findSubcollectionByName(const QString &name) const {
    const QString trimmed = name.trimmed();
    for (const auto &child : m_children) {
        if (child && child->isComposite()) {
            auto sub = std::dynamic_pointer_cast<BookCollection>(child);
            if (sub && sub->name().compare(trimmed, Qt::CaseInsensitive) == 0) {
                return sub;
            }
        }
    }
    return nullptr;
}

void BookCollection::mergeFrom(const BookCollection &other, const QHash<QString, QString> &bookIdMap) {
    for (const auto &child : other.children()) {
        if (!child) {
            continue;
        }
        if (child->isComposite()) {
            auto otherSub = std::dynamic_pointer_cast<BookCollection>(child);
            if (!otherSub || otherSub->name().isEmpty()) {
                continue;
            }
            auto targetSub = findSubcollectionByName(otherSub->name());
            if (!targetSub) {
                targetSub = addSubcollection(otherSub->name());
            }
            if (targetSub) {
                targetSub->mergeFrom(*otherSub, bookIdMap);
            }
        } else {
            auto leaf = std::dynamic_pointer_cast<BookLeaf>(child);
            if (!leaf) {
                continue;
            }
            const QString mappedId = bookIdMap.value(leaf->bookId(), QString());
            if (!mappedId.isEmpty()) {
                addBookLeaf(mappedId, leaf->name());
            }
        }
    }
}

std::shared_ptr<BookCollection> BookCollection::createRoot() {
    return std::make_shared<BookCollection>(QStringLiteral("Моя библиотека"), QStringLiteral("root"));
}

std::shared_ptr<BookCollection> BookCollection::fromJson(const QJsonObject &obj, bool *ok) {
    if (ok) {
        *ok = false;
    }

    const QString name = obj.value(QStringLiteral("name")).toString().trimmed();
    if (name.isEmpty()) {
        return nullptr;
    }
    const QString id = obj.value(QStringLiteral("id")).toString().trimmed();
    auto col = std::make_shared<BookCollection>(name, id);

    const QJsonArray childrenArray = obj.value(QStringLiteral("children")).toArray();
    for (const QJsonValue &val : childrenArray) {
        if (!val.isObject()) {
            continue;
        }
        const QJsonObject childObj = val.toObject();
        const QString type = childObj.value(QStringLiteral("type")).toString();
        if (type == QStringLiteral("collection")) {
            bool subOk = false;
            auto sub = BookCollection::fromJson(childObj, &subOk);
            if (subOk && sub) {
                col->addChild(sub);
            }
        } else if (type == QStringLiteral("book")) {
            const QString bookId = childObj.value(QStringLiteral("bookId")).toString().trimmed();
            if (!bookId.isEmpty()) {
                col->addBookLeaf(bookId);
            }
        }
    }

    if (ok) {
        *ok = true;
    }
    return col;
}
