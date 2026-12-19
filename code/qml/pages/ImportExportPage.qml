import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12
import "../components"

Item {
    id: page

    signal closeRequested()

    Rectangle {
        anchors.fill: parent
        color: "#FFFFFF"
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // Шапка экрана
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 74
            color: "#FFFFFF"

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 28
                anchors.rightMargin: 28

                Text {
                    text: "Импорт / экспорт библиотеки"
                    font.pixelSize: 26
                    font.weight: Font.Bold
                    color: "#0F172A"
                }

                Item { Layout.fillWidth: true }

                StyledButton {
                    text: "Закрыть"
                    variant: "default"
                    implicitHeight: 40
                    horizontalPaddingValue: 26
                    onClicked: page.closeRequested()
                }
            }

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                height: 1
                color: "#CBD5E1"
            }
        }

        // Центральная карточка импорта / экспорта (рис. 12 в стиле рис. 18)
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            Rectangle {
                anchors.centerIn: parent
                width: Math.min(680, parent.width - 56)
                implicitHeight: cardContent.implicitHeight + 56
                radius: 8
                color: "#FFFFFF"
                border.width: 1
                border.color: "#64748B"

                ColumnLayout {
                    id: cardContent
                    anchors.fill: parent
                    anchors.margins: 28
                    spacing: 18

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 4

                        Text {
                            Layout.fillWidth: true
                            text: "Работа с файлами библиотеки"
                            font.pixelSize: 20
                            font.weight: Font.Bold
                            color: "#0F172A"
                            horizontalAlignment: Text.AlignHCenter
                        }

                        Text {
                            Layout.fillWidth: true
                            text: "Активный профиль: " + bookManager.currentProfileName
                            font.pixelSize: 13
                            color: "#64748B"
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 8

                        Text {
                            text: "Выбранный JSON-файл:"
                            font.pixelSize: 14
                            color: "#1E293B"
                        }

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 12

                            StyledTextField {
                                id: filePathField
                                Layout.fillWidth: true
                                implicitHeight: 42
                                placeholderText: "Файл не выбран"
                            }

                            StyledButton {
                                text: "Обзор..."
                                variant: "default"
                                implicitHeight: 42
                                horizontalPaddingValue: 22
                                onClicked: {
                                    var selected = bookManager.browseJsonFile(false)
                                    if (selected && selected.length > 0) {
                                        filePathField.text = selected
                                    }
                                }
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 1
                        color: "#CBD5E1"
                    }

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 8

                        Text {
                            text: "Импортировать библиотеку из JSON-файла (добавление к текущему профилю)"
                            font.pixelSize: 14
                            color: "#1E293B"
                            wrapMode: Text.WordWrap
                            Layout.fillWidth: true
                        }

                        StyledButton {
                            text: "Импортировать"
                            variant: "primary"
                            implicitHeight: 42
                            Layout.preferredWidth: 190
                            onClicked: {
                                if (bookManager.importLibrary(filePathField.text)) {
                                    page.closeRequested()
                                }
                            }
                        }
                    }

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 8

                        Text {
                            text: "Экспортировать библиотеку текущего профиля в JSON-файл"
                            font.pixelSize: 14
                            color: "#1E293B"
                            wrapMode: Text.WordWrap
                            Layout.fillWidth: true
                        }

                        StyledButton {
                            text: "Экспортировать"
                            variant: "default"
                            implicitHeight: 42
                            Layout.preferredWidth: 190
                            onClicked: {
                                var target = filePathField.text.trim()
                                if (target.length === 0) {
                                    target = bookManager.browseJsonFile(true)
                                    if (!target || target.length === 0)
                                        return
                                    filePathField.text = target
                                }
                                if (bookManager.exportLibrary(target)) {
                                    page.closeRequested()
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
