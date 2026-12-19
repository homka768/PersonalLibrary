import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12
import "../components"

Item {
    id: page

    property string statusBannerText: ""
    property bool statusBannerError: false
    property bool statusBannerVisible: false

    signal addBookRequested()
    signal editBookRequested(string bookId)
    signal deleteBookRequested(string bookId, string title)
    signal openCollectionsRequested()
    signal openImportExportRequested()

    function showStatusNotification(text, isError) {
        statusBannerText = text
        statusBannerError = isError
        statusBannerVisible = true
        statusTimer.restart()
    }

    Timer {
        id: statusTimer
        interval: 5000
        repeat: false
        onTriggered: page.statusBannerVisible = false
    }

    Shortcut {
        sequence: "Ctrl+F"
        enabled: page.visible
        onActivated: {
            searchField.forceActiveFocus()
            searchField.selectAll()
        }
    }

    Connections {
        target: bookManager

        onSearchQueryChanged: {
            if (searchField.text !== bookManager.searchQuery)
                searchField.text = bookManager.searchQuery
        }

        onCurrentProfileIndexChanged: {
            if (profileCombo.currentIndex !== bookManager.currentProfileIndex)
                profileCombo.currentIndex = bookManager.currentProfileIndex
        }

        onSortModeChanged: {
            if (sortCombo.currentIndex !== bookManager.sortMode)
                sortCombo.currentIndex = bookManager.sortMode
        }
    }

    Rectangle {
        anchors.fill: parent
        color: "#FFFFFF"
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // 1. Шапка приложения
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 74
            color: "#FFFFFF"

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 28
                anchors.rightMargin: 28
                spacing: 16

                Text {
                    text: "Персональная библиотека"
                    font.pixelSize: 26
                    font.weight: Font.Bold
                    color: "#0F172A"
                }

                Item { Layout.fillWidth: true }

                StyledComboBox {
                    id: profileCombo
                    Layout.preferredWidth: 270
                    implicitHeight: 44
                    displayPrefix: "Профиль: "
                    model: bookManager.profileNames
                    currentIndex: bookManager.currentProfileIndex
                    onActivated: {
                        bookManager.currentProfileIndex = index
                    }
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

        // 2. Оптимизированная верхняя панель инструментов (рис. 18)
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 78
            color: "#FFFFFF"

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 28
                anchors.rightMargin: 28
                spacing: 14

                StyledButton {
                    text: "+ Добавить книгу"
                    variant: "primary"
                    Layout.preferredWidth: 205
                    implicitHeight: 50
                    font.pixelSize: 15
                    onClicked: page.addBookRequested()
                }

                Item {
                    Layout.fillWidth: true
                    implicitHeight: 50

                    StyledTextField {
                        id: searchField
                        anchors.fill: parent
                        implicitHeight: 50
                        rightPadding: 72
                        placeholderText: "Поиск по названию, автору или жанру..."
                        Component.onCompleted: text = bookManager.searchQuery
                        onTextChanged: {
                            if (bookManager.searchQuery !== text)
                                bookManager.searchQuery = text
                        }
                    }

                    Rectangle {
                        anchors.right: parent.right
                        anchors.rightMargin: 12
                        anchors.verticalCenter: parent.verticalCenter
                        width: 50
                        height: 26
                        radius: 4
                        color: "#F8FAFC"
                        border.width: 1
                        border.color: "#CBD5E1"

                        Text {
                            anchors.centerIn: parent
                            text: "Ctrl+F"
                            font.pixelSize: 12
                            color: "#64748B"
                        }
                    }
                }

                StyledButton {
                    text: "Сброс"
                    variant: "default"
                    Layout.preferredWidth: 96
                    implicitHeight: 50
                    font.pixelSize: 14
                    onClicked: {
                        bookManager.resetFilters()
                    }
                }

                StyledComboBox {
                    id: sortCombo
                    Layout.preferredWidth: 268
                    implicitHeight: 50
                    displayPrefix: "Сорт: "
                    model: bookManager.sortModes
                    currentIndex: bookManager.sortMode
                    onActivated: {
                        bookManager.sortMode = index
                    }
                }
            }

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                height: 1
                color: "#E2E8F0"
            }
        }

        // 3. Вкладки статусов чтения со счётчиками
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 72
            color: "#FFFFFF"

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 28
                anchors.rightMargin: 28
                spacing: 14

                StyledButton {
                    variant: "tab"
                    active: bookManager.statusFilter === 0
                    implicitHeight: 44
                    Layout.preferredWidth: 192
                    text: "Все книги (" + bookManager.totalCount + ")"
                    onClicked: bookManager.statusFilter = 0
                }

                StyledButton {
                    variant: "tab"
                    active: bookManager.statusFilter === 1
                    implicitHeight: 44
                    Layout.preferredWidth: 184
                    text: "Читаю (" + bookManager.readingCount + ")"
                    onClicked: bookManager.statusFilter = 1
                }

                StyledButton {
                    variant: "tab"
                    active: bookManager.statusFilter === 2
                    implicitHeight: 44
                    Layout.preferredWidth: 202
                    text: "Прочитано (" + bookManager.readCount + ")"
                    onClicked: bookManager.statusFilter = 2
                }

                StyledButton {
                    variant: "tab"
                    active: bookManager.statusFilter === 3
                    implicitHeight: 44
                    Layout.preferredWidth: 222
                    text: "Хочу прочитать (" + bookManager.wantToReadCount + ")"
                    onClicked: bookManager.statusFilter = 3
                }

                Item { Layout.fillWidth: true }
            }

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                height: 1
                color: "#CBD5E1"
            }
        }

        // 4. Каталог книг (сетка карточек 2x2 с прокруткой)
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            GridView {
                id: booksGrid
                anchors.fill: parent
                anchors.leftMargin: 28
                anchors.rightMargin: 28
                anchors.topMargin: 22
                anchors.bottomMargin: 18
                clip: true
                boundsBehavior: Flickable.StopAtBounds

                property int columnsCount: 2
                property int cardSpacing: 20

                cellWidth: Math.floor((width + cardSpacing) / columnsCount)
                cellHeight: 228

                model: bookListModel

                ScrollBar.vertical: ScrollBar {
                    policy: ScrollBar.AsNeeded
                }

                delegate: Item {
                    width: booksGrid.cellWidth
                    height: booksGrid.cellHeight

                    BookCard {
                        anchors.fill: parent
                        anchors.rightMargin: booksGrid.cardSpacing
                        anchors.bottomMargin: booksGrid.cardSpacing
                        bookId: model.bookId
                        title: model.title
                        author: model.author
                        genre: model.genre
                        year: model.year
                        statusText: model.statusText
                        tagsText: model.tagsText

                        onEditRequested: page.editBookRequested(bookId)
                        onDeleteRequested: page.deleteBookRequested(bookId, title)
                    }
                }
            }

            // Пустое состояние каталога
            ColumnLayout {
                anchors.centerIn: parent
                visible: bookManager.filteredCount === 0
                spacing: 12
                width: Math.min(480, parent.width - 64)

                Text {
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 18
                    font.weight: Font.DemiBold
                    color: "#334155"
                    text: bookManager.totalCount === 0
                          ? "Библиотека профиля «" + bookManager.currentProfileName + "» пуста"
                          : "Книги не найдены"
                }

                Text {
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.WordWrap
                    font.pixelSize: 14
                    color: "#64748B"
                    text: bookManager.totalCount === 0
                          ? "Нажмите «+ Добавить книгу» в верхней панели или импортируйте каталог из JSON-файла."
                          : "Попробуйте изменить поисковый запрос, переключить вкладку статуса или нажать «Сброс»."
                }
            }
        }

        // 5. Нижняя панель (унифицированная высота кнопок 40 px + статус-бар)
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 68
            color: "#FFFFFF"

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                height: 1
                color: "#CBD5E1"
            }

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 28
                anchors.rightMargin: 28
                spacing: 14

                StyledButton {
                    text: "Управление коллекциями"
                    variant: "default"
                    implicitHeight: 40
                    horizontalPaddingValue: 20
                    onClicked: page.openCollectionsRequested()
                }

                StyledButton {
                    text: "Импорт / экспорт"
                    variant: "default"
                    implicitHeight: 40
                    horizontalPaddingValue: 20
                    onClicked: page.openImportExportRequested()
                }

                Item { Layout.fillWidth: true }

                // Уведомление в статус-баре (рис. 18)
                Rectangle {
                    id: statusPill
                    visible: opacity > 0.01
                    opacity: page.statusBannerVisible ? 1.0 : 0.0
                    radius: 6
                    implicitHeight: 34
                    implicitWidth: Math.min(380, statusTextLabel.implicitWidth + 28)
                    color: page.statusBannerError ? "#FEF2F2" : "#EBFBF2"
                    border.width: 1
                    border.color: page.statusBannerError ? "#C53030" : "#2F855A"

                    Behavior on opacity {
                        NumberAnimation { duration: 180; easing.type: Easing.InOutQuad }
                    }

                    Text {
                        id: statusTextLabel
                        anchors.centerIn: parent
                        width: Math.min(implicitWidth, 352)
                        text: (page.statusBannerError ? "✕ " : "✓ ") + page.statusBannerText
                        font.pixelSize: 13
                        font.weight: Font.Medium
                        color: page.statusBannerError ? "#9B2C2C" : "#1E6B45"
                        elide: Text.ElideRight
                    }
                }

                Row {
                    spacing: 4
                    Layout.leftMargin: 8

                    Text {
                        text: "Всего книг в библиотеке:"
                        font.pixelSize: 14
                        color: "#334155"
                    }

                    Text {
                        text: String(bookManager.totalCount)
                        font.pixelSize: 14
                        font.weight: Font.Bold
                        color: "#0F172A"
                    }
                }
            }
        }
    }
}
