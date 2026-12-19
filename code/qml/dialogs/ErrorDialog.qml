import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12
import "../components"

Popup {
    id: dialog

    property string errorTitle: "Ошибка операции"
    property string errorMessage: ""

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
    }
    exit: Transition {
        NumberAnimation { property: "opacity"; from: 1.0; to: 0.0; duration: 100; easing.type: Easing.InCubic }
    }

    function openError(title, message) {
        errorTitle = title && title.length > 0 ? title : "Ошибка операции"
        errorMessage = message
        open()
    }

    background: Rectangle {
        radius: 10
        color: "#FFFFFF"
        border.width: 1.5
        border.color: "#C53030"
    }

    contentItem: ColumnLayout {
        spacing: 0

        ColumnLayout {
            Layout.fillWidth: true
            Layout.margins: 24
            spacing: 12

            Text {
                Layout.fillWidth: true
                text: dialog.errorTitle
                font.pixelSize: 19
                font.weight: Font.Bold
                color: "#9B2C2C"
                horizontalAlignment: Text.AlignHCenter
            }

            Text {
                Layout.fillWidth: true
                text: dialog.errorMessage
                font.pixelSize: 14
                color: "#334155"
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
            }
        }

        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 64
            color: "#FEF2F2"
            radius: 10

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                height: 10
                color: "#FEF2F2"
            }

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                height: 1
                color: "#FECACA"
            }

            StyledButton {
                anchors.centerIn: parent
                text: "OK"
                variant: "dangerSolid"
                implicitHeight: 38
                horizontalPaddingValue: 32
                onClicked: dialog.close()
            }
        }
    }
}
