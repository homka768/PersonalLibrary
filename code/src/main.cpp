#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QUrl>

#include "logic/BookManager.h"

int main(int argc, char *argv[]) {
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);

    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("PersonalLibrary"));
    app.setOrganizationName(QStringLiteral("SibSUTIS"));

    BookManager bookManager;
    QObject::connect(&app, &QCoreApplication::aboutToQuit, &bookManager, &BookManager::saveAll);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("bookManager"), &bookManager);
    engine.rootContext()->setContextProperty(QStringLiteral("bookListModel"), bookManager.bookModel());
    engine.rootContext()->setContextProperty(QStringLiteral("collectionTreeModel"), bookManager.collectionTreeModel());
    engine.rootContext()->setContextProperty(QStringLiteral("collectionBooksModel"), bookManager.collectionBooksModel());

    const QUrl url(QStringLiteral("qrc:/qml/main.qml"));
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreated,
        &app,
        [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl) {
                QCoreApplication::exit(-1);
            }
        },
        Qt::QueuedConnection);

    engine.load(url);
    return app.exec();
}
