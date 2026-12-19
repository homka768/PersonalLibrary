import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12
import "../components"

Popup {
    id: dialog

    property string targetBookId: ""
    property string targetBookTitle: ""

    parent: Overlay.overlay
    x: parent ? Math.round((parent.width - width) / 2) : 0
    y: parent ? Math.round((parent.height - height) / 2) : 0
    width: Math.min(460, (parent ? parent.width : 1280) - 48)
    padding: 0
    modal: true
    focus: true
    closePolicy: Popup.CloseOnEscape

    Overlay.modal: Rectangle {
        color: "#590F172A"
    }

    enter: Transition {
        NumberAnimation { property: "opacity"; from: 0.0; to: 1.0; duration: 140; easing.type: Easing.OutCubic }
        NumberAnimation { property: "scale"; from: 0.96; to: 1.0; duration: 140; easing.type: Easing.OutCubic }
    }
    exit: Transition {
        NumberAnimation { property: "opacity"; from: 1.0; to: 0.0; duration: 100; easing.type: Easing.InCubic }
    }

    function openForBook(bookId, bookTitle) {
        targetBookId = bookId
        targetBookTitle = bookTitle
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
            spacing: 12

            Text {
                Layout.fillWidth: true
                text: "Подтверждение удаления"
                font.pixelSize: 19
                font.weight: Font.Bold
                color: "#0F172A"
                horizontalAlignment: Text.AlignHCenter
            }

            Text {
                Layout.fillWidth: true
                text: "Удалить книгу «" + dialog.targetBookTitle + "»?"
                font.pixelSize: 15
                color: "#334155"
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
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
                anchors.centerIn: parent
                spacing: 14

                StyledButton {
                    text: "Удалить"
                    variant: "dangerSolid"
                    implicitHeight: 40
                    horizontalPaddingValue: 24
                    onClicked: {
                        bookManager.deleteBook(dialog.targetBookId)
                        dialog.close()
                    }
                }

                StyledButton {
                    text: "Отмена"
                    variant: "default"
                    implicitHeight: 40
                    horizontalPaddingValue: 24
                    onClicked: dialog.close()
                }
            }
        }
    }
}
