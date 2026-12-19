import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12
import "../components"

Popup {
    id: dialog

    property var booksList: []
    property var collectionsList: []

    parent: Overlay.overlay
    x: parent ? Math.round((parent.width - width) / 2) : 0
    y: parent ? Math.round((parent.height - height) / 2) : 0
    width: Math.min(520, (parent ? parent.width : 1280) - 48)
    padding: 0
    modal: true
    focus: true
    closePolicy: Popup.CloseOnEscape

    Overlay.modal: Rectangle {
        color: "#590F172A"
    }

    enter: Transition {
        NumberAnimation { property: "opacity"; from: 0.0; to: 1.0; duration: 140; easing.type: Easing.OutCubic }
    }
    exit: Transition {
        NumberAnimation { property: "opacity"; from: 1.0; to: 0.0; duration: 100; easing.type: Easing.InCubic }
    }

    function openMoveDialog(preselectedBookId, preselectedCollectionId) {
        booksList = bookManager.allUserBooks()
        collectionsList = bookManager.allCollectionsFlat()

        var bIdx = 0
        if (preselectedBookId && preselectedBookId.length > 0) {
            for (var i = 0; i < booksList.length; ++i) {
                if (booksList[i].bookId === preselectedBookId) {
                    bIdx = i
                    break
                }
            }
        }
        bookCombo.currentIndex = booksList.length > 0 ? bIdx : -1

        var cIdx = 0
        if (preselectedCollectionId && preselectedCollectionId.length > 0) {
            for (var j = 0; j < collectionsList.length; ++j) {
                if (collectionsList[j].collectionId === preselectedCollectionId) {
                    cIdx = j
                    break
                }
            }
        }
        collectionCombo.currentIndex = collectionsList.length > 0 ? cIdx : -1

        open()
    }

    background: Rectangle {
        radius: 10
        color: "#FFFFFF"
        border.width: 1
        border.color: "#94A3B8"
    }

    contentItem: ColumnLayout {
        spacing: 0

        ColumnLayout {
            Layout.fillWidth: true
            Layout.margins: 24
            spacing: 14

            Text {
                Layout.fillWidth: true
                text: "Переместить книгу в коллекцию"
                font.pixelSize: 19
                font.weight: Font.Bold
                color: "#0F172A"
            }

            Text {
                visible: dialog.booksList.length === 0
                Layout.fillWidth: true
                text: "В библиотеке пока нет книг для перемещения. Сначала добавьте книгу в каталог."
                font.pixelSize: 14
                color: "#64748B"
                wrapMode: Text.WordWrap
            }

            ColumnLayout {
                visible: dialog.booksList.length > 0
                Layout.fillWidth: true
                spacing: 6

                Text {
                    text: "Выберите книгу:"
                    font.pixelSize: 14
                    color: "#1E293B"
                }

                StyledComboBox {
                    id: bookCombo
                    Layout.fillWidth: true
                    model: dialog.booksList
                    textRole: "label"
                }
            }

            ColumnLayout {
                visible: dialog.booksList.length > 0
                Layout.fillWidth: true
                spacing: 6

                Text {
                    text: "Целевая коллекция:"
                    font.pixelSize: 14
                    color: "#1E293B"
                }

                StyledComboBox {
                    id: collectionCombo
                    Layout.fillWidth: true
                    model: dialog.collectionsList
                    textRole: "label"
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 66
            color: "#F8FAFC"
            radius: 10

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                height: 10
                color: "#F8FAFC"
            }

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                height: 1
                color: "#E2E8F0"
            }

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 24
                anchors.rightMargin: 24
                spacing: 12

                Item { Layout.fillWidth: true }

                StyledButton {
                    text: "Переместить"
                    variant: "primary"
                    enabled: dialog.booksList.length > 0 && bookCombo.currentIndex >= 0 && collectionCombo.currentIndex >= 0
                    implicitHeight: 40
                    horizontalPaddingValue: 22
                    onClicked: {
                        var selectedBook = dialog.booksList[bookCombo.currentIndex]
                        var selectedCol = dialog.collectionsList[collectionCombo.currentIndex]
                        if (selectedBook && selectedCol) {
                            bookManager.moveBookToCollection(selectedBook.bookId, selectedCol.collectionId)
                            dialog.close()
                        }
                    }
                }

                StyledButton {
                    text: "Отмена"
                    variant: "default"
                    implicitHeight: 40
                    horizontalPaddingValue: 20
                    onClicked: dialog.close()
                }
            }
        }
    }
}
