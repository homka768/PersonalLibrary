import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12
import "../components"

Popup {
    id: dialog

    property bool editMode: false
    property string bookId: ""
    property string errorText: ""

    property bool titleInvalid: false
    property bool authorInvalid: false
    property bool yearInvalid: false

    property var filteredAuthors: []

    parent: Overlay.overlay
    x: parent ? Math.round((parent.width - width) / 2) : 0
    y: parent ? Math.round((parent.height - height) / 2) : 0
    width: Math.min(620, (parent ? parent.width : 1280) - 48)
    padding: 0
    modal: true
    focus: true
    closePolicy: Popup.CloseOnEscape

    Overlay.modal: Rectangle {
        color: "#590F172A"
    }

    enter: Transition {
        NumberAnimation { property: "opacity"; from: 0.0; to: 1.0; duration: 150; easing.type: Easing.OutCubic }
        NumberAnimation { property: "scale"; from: 0.96; to: 1.0; duration: 150; easing.type: Easing.OutCubic }
    }
    exit: Transition {
        NumberAnimation { property: "opacity"; from: 1.0; to: 0.0; duration: 110; easing.type: Easing.InCubic }
    }

    function openForAdd() {
        editMode = false
        bookId = ""
        titleField.text = ""
        authorField.text = ""
        yearField.text = ""
        genreCombo.currentIndex = 0
        statusCombo.currentIndex = 2 // По умолчанию «Хочу прочитать»
        tagsField.text = ""
        clearValidation()
        open()
        titleField.forceActiveFocus()
    }

    function openForEdit(id) {
        var data = bookManager.getBookById(id)
        if (!data || !data.bookId)
            return

        editMode = true
        bookId = data.bookId
        titleField.text = data.title
        authorField.text = data.author
        yearField.text = String(data.year)

        var gIdx = bookManager.genres.indexOf(data.genre)
        genreCombo.currentIndex = gIdx >= 0 ? gIdx : 0
        statusCombo.currentIndex = data.statusIndex >= 0 ? data.statusIndex : 2
        tagsField.text = data.tagsText
        clearValidation()
        open()
        titleField.forceActiveFocus()
    }

    function clearValidation() {
        titleInvalid = false
        authorInvalid = false
        yearInvalid = false
        errorText = ""
        filteredAuthors = []
    }

    function updateAuthorSuggestions() {
        var q = authorField.text.trim().toLowerCase()
        if (q.length < 1) {
            filteredAuthors = []
            return
        }
        var authors = bookManager.knownAuthors
        var matches = []
        for (var i = 0; i < authors.length; ++i) {
            var name = authors[i]
            if (name.toLowerCase().indexOf(q) !== -1 && name.toLowerCase() !== q) {
                matches.push(name)
                if (matches.length >= 5)
                    break
            }
        }
        filteredAuthors = matches
    }

    function submit() {
        var t = titleField.text.trim()
        var a = authorField.text.trim()
        var yStr = yearField.text.trim()
        var yNum = parseInt(yStr, 10)

        titleInvalid = (t.length === 0)
        authorInvalid = (a.length === 0)
        yearInvalid = (yStr.length === 0 || isNaN(yNum) || yNum < 1000 || yNum > 2100)

        if (titleInvalid || authorInvalid || yearInvalid) {
            errorText = "Заполните обязательные поля (название, автор и корректный год от 1000 до 2100)."
            return
        }

        var ok = false
        if (editMode) {
            ok = bookManager.updateBook(bookId, t, a, yNum, genreCombo.currentText, statusCombo.currentIndex, tagsField.text)
        } else {
            ok = bookManager.addBook(t, a, yNum, genreCombo.currentText, statusCombo.currentIndex, tagsField.text)
        }

        if (ok) {
            close()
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

        // Заголовок
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 62
            color: "transparent"

            Text {
                anchors.centerIn: parent
                text: dialog.editMode ? "Редактирование книги" : "Добавление новой книги"
                font.pixelSize: 20
                font.weight: Font.Bold
                color: "#0F172A"
            }

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                height: 1
                color: "#E2E8F0"
            }
        }

        // Поля формы
        Item {
            Layout.fillWidth: true
            implicitHeight: formGrid.implicitHeight + 40

            GridLayout {
                id: formGrid
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                anchors.margins: 24
                columns: 2
                columnSpacing: 18
                rowSpacing: 14

                Text {
                    text: "Название книги:"
                    font.pixelSize: 14
                    color: "#1E293B"
                    Layout.preferredWidth: 165
                }
                StyledTextField {
                    id: titleField
                    Layout.fillWidth: true
                    placeholderText: "Введите название..."
                    invalid: dialog.titleInvalid
                    KeyNavigation.tab: authorField
                    onTextChanged: {
                        if (dialog.titleInvalid && text.trim().length > 0)
                            dialog.titleInvalid = false
                    }
                    onAccepted: dialog.submit()
                }

                Text {
                    text: "Автор:"
                    font.pixelSize: 14
                    color: "#1E293B"
                    Layout.preferredWidth: 165
                }
                Item {
                    Layout.fillWidth: true
                    implicitHeight: authorField.implicitHeight
                    z: 10

                    StyledTextField {
                        id: authorField
                        anchors.fill: parent
                        placeholderText: "Введите автора..."
                        invalid: dialog.authorInvalid
                        KeyNavigation.tab: yearField
                        onTextChanged: {
                            if (dialog.authorInvalid && text.trim().length > 0)
                                dialog.authorInvalid = false
                            dialog.updateAuthorSuggestions()
                        }
                        onActiveFocusChanged: {
                            if (!activeFocus)
                                dialog.filteredAuthors = []
                        }
                        onAccepted: dialog.submit()
                    }

                    // Подсказки автодополнения авторов (оптимизация из п. 5.3)
                    Rectangle {
                        visible: authorField.activeFocus && dialog.filteredAuthors.length > 0
                        anchors.top: authorField.bottom
                        anchors.topMargin: 2
                        anchors.left: parent.left
                        anchors.right: parent.right
                        height: suggestionList.contentHeight + 2
                        radius: 6
                        color: "#FFFFFF"
                        border.width: 1
                        border.color: "#94A3B8"
                        z: 20

                        ListView {
                            id: suggestionList
                            anchors.fill: parent
                            anchors.margins: 1
                            model: dialog.filteredAuthors
                            delegate: Rectangle {
                                width: suggestionList.width
                                height: 32
                                color: sugMouse.containsMouse ? "#EBF3FC" : "#FFFFFF"

                                Text {
                                    anchors.verticalCenter: parent.verticalCenter
                                    anchors.left: parent.left
                                    anchors.leftMargin: 12
                                    anchors.right: parent.right
                                    anchors.rightMargin: 12
                                    text: modelData
                                    font.pixelSize: 13
                                    color: "#1E293B"
                                    elide: Text.ElideRight
                                }

                                MouseArea {
                                    id: sugMouse
                                    anchors.fill: parent
                                    hoverEnabled: true
                                    onPressed: {
                                        authorField.text = modelData
                                        dialog.filteredAuthors = []
                                        yearField.forceActiveFocus()
                                    }
                                }
                            }
                        }
                    }
                }

                Text {
                    text: "Год издания:"
                    font.pixelSize: 14
                    color: "#1E293B"
                    Layout.preferredWidth: 165
                }
                StyledTextField {
                    id: yearField
                    Layout.fillWidth: true
                    placeholderText: "Например, 1866"
                    invalid: dialog.yearInvalid
                    validator: IntValidator { bottom: 1000; top: 2100 }
                    KeyNavigation.tab: tagsField
                    onTextChanged: {
                        if (dialog.yearInvalid && text.trim().length > 0)
                            dialog.yearInvalid = false
                    }
                    onAccepted: dialog.submit()
                }

                Text {
                    text: "Жанр:"
                    font.pixelSize: 14
                    color: "#1E293B"
                    Layout.preferredWidth: 165
                }
                StyledComboBox {
                    id: genreCombo
                    Layout.fillWidth: true
                    model: bookManager.genres
                }

                Text {
                    text: "Статус чтения:"
                    font.pixelSize: 14
                    color: "#1E293B"
                    Layout.preferredWidth: 165
                }
                StyledComboBox {
                    id: statusCombo
                    Layout.fillWidth: true
                    model: bookManager.statuses
                }

                Text {
                    text: "Теги (через запятую):"
                    font.pixelSize: 14
                    color: "#1E293B"
                    Layout.preferredWidth: 165
                }
                StyledTextField {
                    id: tagsField
                    Layout.fillWidth: true
                    placeholderText: "Например, классика, избранное"
                    onAccepted: dialog.submit()
                }
            }
        }

        // Сообщение валидации
        Text {
            visible: dialog.errorText.length > 0
            Layout.fillWidth: true
            Layout.leftMargin: 24
            Layout.rightMargin: 24
            Layout.bottomMargin: 10
            text: dialog.errorText
            font.pixelSize: 13
            color: "#C53030"
            wrapMode: Text.WordWrap
        }

        // Нижняя панель кнопок
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 68
            color: "#F8FAFC"
            radius: 10

            // Скрываем верхнее скругление подложки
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
                    text: "Сохранить"
                    variant: "primary"
                    implicitHeight: 40
                    horizontalPaddingValue: 24
                    onClicked: dialog.submit()
                }

                StyledButton {
                    text: "Отмена"
                    variant: "default"
                    implicitHeight: 40
                    horizontalPaddingValue: 22
                    onClicked: dialog.close()
                }
            }
        }
    }
}
