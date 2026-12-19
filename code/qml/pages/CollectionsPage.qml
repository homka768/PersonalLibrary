import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12
import "../components"

Item {
    id: page

    property string highlightedBookId: ""

    signal backRequested()
    signal createSubfolderRequested(string parentId, string parentName)
    signal moveBookRequested(string bookId, string targetCollectionId)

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
                    text: "Коллекции"
                    font.pixelSize: 26
                    font.weight: Font.Bold
                    color: "#0F172A"
                }

                Item { Layout.fillWidth: true }

                StyledButton {
                    text: "Назад"
                    variant: "default"
                    implicitHeight: 40
                    horizontalPaddingValue: 26
                    onClicked: page.backRequested()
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

        // Две колонки: Дерево коллекций и Книги в коллекции
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.margins: 28
            spacing: 24

            // Левая колонка — Дерево коллекций (Composite)
            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredWidth: 1
                spacing: 12

                Text {
                    text: "Дерево коллекций"
                    font.pixelSize: 18
                    font.weight: Font.Bold
                    color: "#0F172A"
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    radius: 8
                    color: "#FFFFFF"
                    border.width: 1
                    border.color: "#64748B"

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 18
                        spacing: 12

                        ListView {
                            id: treeList
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            clip: true
                            spacing: 4
                            model: collectionTreeModel

                            ScrollBar.vertical: ScrollBar {
                                policy: ScrollBar.AsNeeded
                            }

                            delegate: Rectangle {
                                width: treeList.width
                                height: 38
                                radius: 6
                                property bool isSelected: model.collectionId === bookManager.selectedCollectionId

                                color: isSelected ? "#EBF3FC" : (rowMouse.containsMouse ? "#F8FAFC" : "transparent")
                                border.width: isSelected ? 1 : 0
                                border.color: "#1D56A3"

                                MouseArea {
                                    id: rowMouse
                                    anchors.fill: parent
                                    hoverEnabled: true
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: {
                                        page.highlightedBookId = ""
                                        bookManager.selectCollection(model.collectionId)
                                    }
                                }

                                RowLayout {
                                    anchors.fill: parent
                                    anchors.leftMargin: 10 + model.depth * 22
                                    anchors.rightMargin: 12
                                    spacing: 6

                                    Item {
                                        width: 20
                                        height: 24

                                        Text {
                                            anchors.centerIn: parent
                                            text: model.hasChildren ? (model.expanded ? "▾" : "▸") : "•"
                                            font.pixelSize: model.hasChildren ? 14 : 12
                                            color: model.hasChildren ? "#1D56A3" : "#94A3B8"
                                        }

                                        MouseArea {
                                            anchors.fill: parent
                                            enabled: model.hasChildren
                                            cursorShape: model.hasChildren ? Qt.PointingHandCursor : Qt.ArrowCursor
                                            onClicked: bookManager.toggleCollectionExpanded(model.collectionId)
                                        }
                                    }

                                    Text {
                                        Layout.fillWidth: true
                                        text: model.name
                                        font.pixelSize: 15
                                        font.weight: (model.isRoot || isSelected) ? Font.DemiBold : Font.Normal
                                        color: isSelected ? "#1D56A3" : "#0F172A"
                                        elide: Text.ElideRight
                                    }

                                    Text {
                                        text: "(" + model.bookCount + ")"
                                        font.pixelSize: 13
                                        color: isSelected ? "#1D56A3" : "#64748B"
                                    }
                                }
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            height: 1
                            color: "#E2E8F0"
                        }

                        Text {
                            Layout.fillWidth: true
                            text: "Выбранная коллекция: " + bookManager.selectedCollectionName
                            font.pixelSize: 14
                            color: "#334155"
                            elide: Text.ElideRight
                        }

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 12

                            StyledButton {
                                text: "Создать подпапку"
                                variant: "primary"
                                implicitHeight: 40
                                horizontalPaddingValue: 18
                                onClicked: {
                                    page.createSubfolderRequested(bookManager.selectedCollectionId,
                                                                  bookManager.selectedCollectionName)
                                }
                            }

                            StyledButton {
                                text: "Переместить книгу"
                                variant: "default"
                                implicitHeight: 40
                                horizontalPaddingValue: 18
                                onClicked: {
                                    page.moveBookRequested(page.highlightedBookId,
                                                           bookManager.selectedCollectionId)
                                }
                            }

                            Item { Layout.fillWidth: true }
                        }
                    }
                }
            }

            // Правая колонка — Книги в выбранной коллекции
            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredWidth: 1
                spacing: 12

                Text {
                    text: "Книги в коллекции"
                    font.pixelSize: 18
                    font.weight: Font.Bold
                    color: "#0F172A"
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    radius: 8
                    color: "#FFFFFF"
                    border.width: 1
                    border.color: "#64748B"

                    ListView {
                        id: booksInColList
                        anchors.fill: parent
                        anchors.margins: 18
                        clip: true
                        spacing: 8
                        model: collectionBooksModel

                        ScrollBar.vertical: ScrollBar {
                            policy: ScrollBar.AsNeeded
                        }

                        delegate: Rectangle {
                            width: booksInColList.width
                            height: 62
                            radius: 6
                            property bool isPicked: model.bookId === page.highlightedBookId

                            color: isPicked ? "#EBF3FC" : (bookMouse.containsMouse ? "#F8FAFC" : "#FFFFFF")
                            border.width: 1
                            border.color: isPicked ? "#1D56A3" : "#CBD5E1"

                            RowLayout {
                                anchors.fill: parent
                                anchors.leftMargin: 14
                                anchors.rightMargin: 14
                                spacing: 12

                                ColumnLayout {
                                    Layout.fillWidth: true
                                    spacing: 2

                                    Text {
                                        Layout.fillWidth: true
                                        text: model.title
                                        font.pixelSize: 15
                                        font.weight: Font.DemiBold
                                        color: "#0F172A"
                                        elide: Text.ElideRight
                                    }

                                    Text {
                                        Layout.fillWidth: true
                                        text: model.author + " · " + model.genre + " · " + model.year
                                        font.pixelSize: 13
                                        color: "#64748B"
                                        elide: Text.ElideRight
                                    }
                                }

                                Rectangle {
                                    radius: 11
                                    color: "#EAF1FA"
                                    border.width: 1
                                    border.color: "#9BB3D3"
                                    implicitHeight: 24
                                    implicitWidth: colStatusTxt.implicitWidth + 16

                                    Text {
                                        id: colStatusTxt
                                        anchors.centerIn: parent
                                        text: model.statusText
                                        font.pixelSize: 12
                                        color: "#1E293B"
                                    }
                                }
                            }

                            MouseArea {
                                id: bookMouse
                                anchors.fill: parent
                                hoverEnabled: true
                                cursorShape: Qt.PointingHandCursor
                                onClicked: page.highlightedBookId = model.bookId
                            }
                        }
                    }

                    Text {
                        anchors.centerIn: parent
                        width: parent.width - 48
                        visible: booksInColList.count === 0
                        horizontalAlignment: Text.AlignHCenter
                        wrapMode: Text.WordWrap
                        font.pixelSize: 14
                        color: "#64748B"
                        text: "В этой коллекции пока нет книг.\nИспользуйте «Переместить книгу», чтобы добавить сюда книгу."
                    }
                }
            }
        }
    }
}
