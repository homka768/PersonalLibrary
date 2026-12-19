import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12
import "../components"

Popup {
    id: dialog

    property string parentCollectionId: ""
    property string parentCollectionName: ""
    property bool nameInvalid: false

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

    function openForParent(parentId, parentName) {
        parentCollectionId = parentId
        parentCollectionName = parentName
        nameField.text = ""
        nameInvalid = false
        open()
        nameField.forceActiveFocus()
    }

    function submit() {
        var trimmed = nameField.text.trim()
        if (trimmed.length === 0) {
            nameInvalid = true
            return
        }
        if (bookManager.createSubcollection(parentCollectionId, trimmed)) {
            close()
        } else {
            nameInvalid = true
        }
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
                text: "Создание подпапки"
                font.pixelSize: 19
                font.weight: Font.Bold
                color: "#0F172A"
            }

            Text {
                Layout.fillWidth: true
                text: "Родительская коллекция: " + dialog.parentCollectionName
                font.pixelSize: 13
                color: "#64748B"
                elide: Text.ElideRight
            }

            StyledTextField {
                id: nameField
                Layout.fillWidth: true
                placeholderText: "Например, Классика"
                invalid: dialog.nameInvalid
                onTextChanged: {
                    if (dialog.nameInvalid && text.trim().length > 0)
                        dialog.nameInvalid = false
                }
                onAccepted: dialog.submit()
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
                    text: "Создать"
                    variant: "primary"
                    implicitHeight: 40
                    horizontalPaddingValue: 22
                    onClicked: dialog.submit()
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
