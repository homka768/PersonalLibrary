#include "models/CollectionTreeModel.h"

CollectionTreeModel::CollectionTreeModel(QObject *parent)
    : QAbstractListModel(parent) {}

int CollectionTreeModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid()) {
        return 0;
    }
    return m_items.size();
}

QVariant CollectionTreeModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= m_items.size()) {
        return QVariant();
    }

    const TreeItem &item = m_items[index.row()];
    switch (role) {
    case IdRole:
        return item.id;
    case NameRole:
        return item.name;
    case DepthRole:
        return item.depth;
    case ExpandedRole:
        return item.expanded;
    case HasChildrenRole:
        return item.hasChildren;
    case IsRootRole:
        return item.isRoot;
    case BookCountRole:
        return item.bookCount;
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> CollectionTreeModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[IdRole] = "collectionId";
    roles[NameRole] = "name";
    roles[DepthRole] = "depth";
    roles[ExpandedRole] = "expanded";
    roles[HasChildrenRole] = "hasChildren";
    roles[IsRootRole] = "isRoot";
    roles[BookCountRole] = "bookCount";
    return roles;
}

void CollectionTreeModel::setRootCollection(const std::shared_ptr<BookCollection> &root) {
    m_root = root;
    m_collapsedIds.clear();
    rebuild();
}

void CollectionTreeModel::toggleExpanded(const QString &collectionId) {
    if (m_collapsedIds.contains(collectionId)) {
        m_collapsedIds.remove(collectionId);
    } else {
        m_collapsedIds.insert(collectionId);
    }
    rebuild();
}

void CollectionTreeModel::ensureExpanded(const QString &collectionId) {
    if (m_collapsedIds.remove(collectionId)) {
        rebuild();
    }
}

void CollectionTreeModel::rebuild() {
    beginResetModel();
    m_items.clear();
    if (m_root) {
        appendRecursive(m_root, 0);
    }
    endResetModel();
}

void CollectionTreeModel::appendRecursive(const std::shared_ptr<BookCollection> &node, int depth) {
    if (!node) {
        return;
    }

    const QVector<std::shared_ptr<BookCollection>> subs = node->subcollections();
    const bool expanded = !m_collapsedIds.contains(node->id());

    TreeItem item;
    item.id = node->id();
    item.name = node->name();
    item.depth = depth;
    item.expanded = expanded;
    item.hasChildren = !subs.isEmpty();
    item.isRoot = (depth == 0);
    item.bookCount = node->bookCount();
    m_items.append(item);

    if (expanded) {
        for (const auto &sub : subs) {
            appendRecursive(sub, depth + 1);
        }
    }
}
