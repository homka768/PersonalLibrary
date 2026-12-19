#ifndef COLLECTIONTREEMODEL_H
#define COLLECTIONTREEMODEL_H

#include <QAbstractListModel>
#include <QSet>
#include <QString>
#include <QVector>
#include <memory>

#include "patterns/LibraryComposite.h"

class CollectionTreeModel : public QAbstractListModel {
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        DepthRole,
        ExpandedRole,
        HasChildrenRole,
        IsRootRole,
        BookCountRole
    };

    explicit CollectionTreeModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setRootCollection(const std::shared_ptr<BookCollection> &root);
    void toggleExpanded(const QString &collectionId);
    void ensureExpanded(const QString &collectionId);
    void rebuild();

private:
    struct TreeItem {
        QString id;
        QString name;
        int depth = 0;
        bool expanded = true;
        bool hasChildren = false;
        bool isRoot = false;
        int bookCount = 0;
    };

    void appendRecursive(const std::shared_ptr<BookCollection> &node, int depth);

    std::shared_ptr<BookCollection> m_root;
    QSet<QString> m_collapsedIds;
    QVector<TreeItem> m_items;
};

#endif // COLLECTIONTREEMODEL_H
