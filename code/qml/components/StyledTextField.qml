import QtQuick 2.12
import QtQuick.Controls 2.12

TextField {
    id: control

    property bool invalid: false
    property int cornerRadius: 6

    implicitHeight: 40
    leftPadding: 14
    rightPadding: 14
    topPadding: 6
    bottomPadding: 6
    selectByMouse: true
    color: "#0F172A"
    placeholderTextColor: "#64748B"
    selectionColor: "#BFDBFE"
    selectedTextColor: "#0F172A"
    font.pixelSize: 14

    background: Rectangle {
        radius: control.cornerRadius
        color: control.readOnly ? "#F8FAFC" : "#FFFFFF"
        border.width: (control.activeFocus || control.invalid) ? 1.5 : 1
        border.color: {
            if (control.invalid)
                return "#C53030"
            if (control.activeFocus)
                return "#1D56A3"
            if (control.hovered)
                return "#334155"
            return "#64748B"
        }

        Behavior on border.color {
            ColorAnimation { duration: 110 }
        }
    }
}
