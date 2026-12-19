QT += quick quickcontrols2 widgets

CONFIG += c++17

TARGET = PersonalLibrary
TEMPLATE = app

msvc: QMAKE_CXXFLAGS += /utf-8

INCLUDEPATH += $$PWD/src

SOURCES += \
    src/main.cpp \
    src/model/Status.cpp \
    src/model/Tag.cpp \
    src/model/Book.cpp \
    src/model/User.cpp \
    src/patterns/SortStrategy.cpp \
    src/patterns/LibraryComposite.cpp \
    src/logic/ListManager.cpp \
    src/logic/BookManager.cpp \
    src/storage/JsonStorage.cpp \
    src/models/BookListModel.cpp \
    src/models/CollectionTreeModel.cpp \
    src/models/CollectionBooksModel.cpp

HEADERS += \
    src/model/Status.h \
    src/model/Tag.h \
    src/model/Book.h \
    src/model/User.h \
    src/patterns/SortStrategy.h \
    src/patterns/LibraryComposite.h \
    src/logic/ListManager.h \
    src/logic/BookManager.h \
    src/storage/JsonStorage.h \
    src/models/BookListModel.h \
    src/models/CollectionTreeModel.h \
    src/models/CollectionBooksModel.h

RESOURCES += qml.qrc

QML_IMPORT_PATH = $$PWD/qml

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
