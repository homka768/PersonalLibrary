import QtQuick 2.12
import QtQuick.Controls 2.12

ComboBox {
    id: control

    property string displayPrefix: ""
    property int cornerRadius: 6

    implicitHeight: 40
    leftPadding: 14
    rightPadding: 34
    font.pixelSize: 14
    hoverEnabled: true

    delegate: ItemDelegate {
        id: delegateItem
        width: control.width
        height: 36
        highlighted: control.highlightedIndex === index

        contentItem: Text {
            text: {
                if (control.textRole) {
                    if (modelData && modelData[control.textRole] !== undefined)
                        return modelData[control.textRole]
                    if (model && model[control.textRole] !== undefined)
                        return model[control.textRole]
                    return ""
                }
                return modelData !== undefined ? String(modelData) : ""
            }
            color: delegateItem.highlighted ? "#1D56A3" : "#1E293B"
            font.pixelSize: 14
            font.weight: control.currentIndex === index ? Font.DemiBold : Font.Normal
            elide: Text.ElideRight
            verticalAlignment: Text.AlignVCenter
            leftPadding: 10
            rightPadding: 10
        }

        background: Rectangle {
            color: delegateItem.highlighted ? "#EBF3FC" : (delegateItem.hovered ? "#F8FAFC" : "#FFFFFF")
        }
    }

    indicator: Text {
        x: control.width - width - 12
        y: (control.height - height) / 2
        text: "▾"
        font.pixelSize: 12
        color: "#334155"
    }

    contentItem: Text {
        leftPadding: control.leftPadding
        rightPadding: control.rightPadding
        text: control.displayPrefix + control.displayText
        font: control.font
        color: "#0F172A"
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }

    background: Rectangle {
        radius: control.cornerRadius
        color: control.pressed ? "#F8FAFC" : "#FFFFFF"
        border.width: (control.activeFocus || control.popup.visible) ? 1.5 : 1
        border.color: (control.activeFocus || control.popup.visible) ? "#1D56A3"
                      : (control.hovered ? "#334155" : "#64748B")

        Behavior on border.color {
            ColorAnimation { duration: 110 }
        }
    }

    popup: Popup {
        y: control.height + 3
        width: control.width
        implicitHeight: Math.min(contentItem.implicitHeight + 2, 260)
        padding: 1

        contentItem: ListView {
            clip: true
            implicitHeight: contentHeight
            model: control.popup.visible ? control.delegateModel : null
            currentIndex: control.highlightedIndex
            ScrollIndicator.vertical: ScrollIndicator {}
        }

        background: Rectangle {
            radius: control.cornerRadius
            color: "#FFFFFF"
            border.width: 1
            border.color: "#94A3B8"
        }
    }
}
