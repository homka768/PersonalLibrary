import QtQuick 2.12
import QtQuick.Layouts 1.12

Rectangle {
    id: card

    property string bookId: ""
    property string title: ""
    property string author: ""
    property string genre: ""
    property int year: 0
    property string statusText: ""
    property string tagsText: ""

    signal editRequested(string bookId)
    signal deleteRequested(string bookId, string title)

    radius: 8
    color: "#FFFFFF"
    border.width: hoverArea.containsMouse ? 1.5 : 1
    border.color: hoverArea.containsMouse ? "#1D56A3" : "#64748B"

    Behavior on border.color {
        ColorAnimation { duration: 120 }
    }

    MouseArea {
        id: hoverArea
        anchors.fill: parent
        hoverEnabled: true
        acceptedButtons: Qt.NoButton
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 7

        Text {
            Layout.fillWidth: true
            text: card.title
            font.pixelSize: 18
            font.weight: Font.Bold
            color: "#0F172A"
            elide: Text.ElideRight
        }

        Text {
            Layout.fillWidth: true
            text: "Автор: " + card.author
            font.pixelSize: 14
            color: "#334155"
            elide: Text.ElideRight
        }

        Text {
            Layout.fillWidth: true
            text: "Жанр / год: " + card.genre + " · " + card.year
            font.pixelSize: 14
            color: "#334155"
            elide: Text.ElideRight
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Text {
                text: "Статус:"
                font.pixelSize: 14
                color: "#334155"
            }

            Rectangle {
                radius: 12
                color: "#EAF1FA"
                border.width: 1
                border.color: "#9BB3D3"
                implicitHeight: 26
                implicitWidth: statusLabel.implicitWidth + 20

                Text {
                    id: statusLabel
                    anchors.centerIn: parent
                    text: card.statusText
                    font.pixelSize: 13
                    font.weight: Font.Medium
                    color: "#1E293B"
                }
            }

            Item { Layout.fillWidth: true }
        }

        Text {
            Layout.fillWidth: true
            visible: card.tagsText.length > 0
            text: "Теги: " + card.tagsText
            font.pixelSize: 12
            color: "#64748B"
            elide: Text.ElideRight
        }

        Item { Layout.fillHeight: true }

        RowLayout {
            Layout.fillWidth: true
            spacing: 10

            Item { Layout.fillWidth: true }

            StyledButton {
                text: "Редактировать"
                variant: "default"
                implicitHeight: 36
                horizontalPaddingValue: 18
                onClicked: card.editRequested(card.bookId)
            }

            StyledButton {
                text: "Удалить"
                variant: "danger"
                implicitHeight: 36
                horizontalPaddingValue: 18
                onClicked: card.deleteRequested(card.bookId, card.title)
            }
        }
    }
}
