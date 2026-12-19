import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Window 2.12
import "pages"
import "dialogs"

ApplicationWindow {
    id: mainWindow

    visible: true
    width: 1280
    height: 800
    minimumWidth: 980
    minimumHeight: 640
    title: "Персональная библиотека"
    color: "#FFFFFF"

    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: catalogPage

        pushEnter: Transition {
            PropertyAnimation {
                property: "opacity"
                from: 0.0
                to: 1.0
                duration: 160
                easing.type: Easing.OutCubic
            }
        }
        pushExit: Transition {
            PropertyAnimation {
                property: "opacity"
                from: 1.0
                to: 0.0
                duration: 120
                easing.type: Easing.InCubic
            }
        }
        popEnter: Transition {
            PropertyAnimation {
                property: "opacity"
                from: 0.0
                to: 1.0
                duration: 160
                easing.type: Easing.OutCubic
            }
        }
        popExit: Transition {
            PropertyAnimation {
                property: "opacity"
                from: 1.0
                to: 0.0
                duration: 120
                easing.type: Easing.InCubic
            }
        }
    }

    CatalogPage {
        id: catalogPage

        onAddBookRequested: bookDialog.openForAdd()
        onEditBookRequested: bookDialog.openForEdit(bookId)
        onDeleteBookRequested: deleteConfirmDialog.openForBook(bookId, title)
        onOpenCollectionsRequested: stackView.push(collectionsPageComponent)
        onOpenImportExportRequested: stackView.push(importExportPageComponent)
    }

    Component {
        id: collectionsPageComponent

        CollectionsPage {
            onBackRequested: stackView.pop()
            onCreateSubfolderRequested: createSubfolderDialog.openForParent(parentId, parentName)
            onMoveBookRequested: moveBookDialog.openMoveDialog(bookId, targetCollectionId)
        }
    }

    Component {
        id: importExportPageComponent

        ImportExportPage {
            onCloseRequested: stackView.pop()
        }
    }

    BookDialog {
        id: bookDialog
    }

    DeleteConfirmDialog {
        id: deleteConfirmDialog
    }

    CreateSubfolderDialog {
        id: createSubfolderDialog
    }

    MoveBookDialog {
        id: moveBookDialog
    }

    ErrorDialog {
        id: errorDialog
    }

    Connections {
        target: bookManager

        onStatusMessage: {
            catalogPage.showStatusNotification(text, isError)
        }

        onOperationError: {
            errorDialog.openError(title, message)
        }
    }
}
