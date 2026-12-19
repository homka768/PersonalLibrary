#ifndef LIBRARYCOMPOSITE_H
#define LIBRARYCOMPOSITE_H

#include <QHash>
#include <QJsonObject>
#include <QSet>
#include <QString>
#include <QVector>
#include <memory>

class LibraryComponent {
public:
    virtual ~LibraryComponent() = default;

    virtual QString id() const = 0;
    virtual QString name() const = 0;
    virtual bool isComposite() const = 0;
    virtual int bookCount() const = 0;
    virtual void collectBookIds(QSet<QString> &outIds) const = 0;
    virtual QJsonObject toJson() const = 0;
};

class BookLeaf : public LibraryComponent {
public:
    explicit BookLeaf(const QString &bookId, const QString &title = QString());

    QString id() const override;
    QString name() const override;
    bool isComposite() const override;
    int bookCount() const override;
    void collectBookIds(QSet<QString> &outIds) const override;
    QJsonObject toJson() const override;

    QString bookId() const;
    void setTitle(const QString &title);

private:
    QString m_bookId;
    QString m_title;
};

class BookCollection : public LibraryComponent, public std::enable_shared_from_this<BookCollection> {
public:
    explicit BookCollection(const QString &name, const QString &id = QString());

    QString id() const override;
    QString name() const override;
    void setName(const QString &name);

    bool isComposite() const override;
    int bookCount() const override;
    void collectBookIds(QSet<QString> &outIds) const override;
    QJsonObject toJson() const override;

    const QVector<std::shared_ptr<LibraryComponent>> &children() const;
    QVector<std::shared_ptr<BookCollection>> subcollections() const;
    QVector<QString> directBookIds() const;

    bool hasSubcollections() const;
    bool containsBookDirect(const QString &bookId) const;

    std::shared_ptr<BookCollection> addSubcollection(const QString &name);
    void addChild(const std::shared_ptr<LibraryComponent> &child);
    bool addBookLeaf(const QString &bookId, const QString &title = QString());
    bool removeBookLeaf(const QString &bookId);
    void removeBookRecursively(const QString &bookId);
    void updateBookTitleRecursively(const QString &bookId, const QString &title);

    std::shared_ptr<BookCollection> findCollectionById(const QString &collectionId);
    std::shared_ptr<BookCollection> findSubcollectionByName(const QString &name) const;
    void mergeFrom(const BookCollection &other, const QHash<QString, QString> &bookIdMap);

    static std::shared_ptr<BookCollection> createRoot();
    static std::shared_ptr<BookCollection> fromJson(const QJsonObject &obj, bool *ok = nullptr);

private:
    QString m_id;
    QString m_name;
    QVector<std::shared_ptr<LibraryComponent>> m_children;
};

#endif // LIBRARYCOMPOSITE_H
