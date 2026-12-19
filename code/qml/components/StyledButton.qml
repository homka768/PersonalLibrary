import QtQuick 2.12
import QtQuick.Controls 2.12

Button {
    id: control

    property string variant: "default" // "default", "primary", "danger", "dangerSolid", "tab"
    property bool active: false
    property int cornerRadius: 6
    property int horizontalPaddingValue: 16

    implicitHeight: 40
    implicitWidth: Math.max(96, labelItem.implicitWidth + horizontalPaddingValue * 2)
    hoverEnabled: true
    font.pixelSize: 14
    font.weight: (variant === "primary" || variant === "dangerSolid" || (variant === "tab" && active))
                 ? Font.DemiBold : Font.Normal

    background: Rectangle {
        radius: control.cornerRadius
        color: {
            if (!control.enabled)
                return "#F1F5F9"
            if (control.variant === "primary") {
                if (control.down) return "#113870"
                if (control.hovered) return "#16468A"
                return "#1D56A3"
            }
            if (control.variant === "dangerSolid") {
                if (control.down) return "#822727"
                if (control.hovered) return "#9B2C2C"
                return "#C53030"
            }
            if (control.variant === "danger") {
                if (control.down) return "#FEE2E2"
                if (control.hovered) return "#FEF2F2"
                return "#FFFFFF"
            }
            if (control.variant === "tab") {
                if (control.active) return "#EBF3FC"
                if (control.down) return "#EDF2F7"
                if (control.hovered) return "#F8FAFC"
                return "#FFFFFF"
            }
            if (control.down) return "#E2E8F0"
            if (control.hovered) return "#F8FAFC"
            return "#FFFFFF"
        }

        border.width: (control.variant === "tab" && control.active) ? 1.5 : 1
        border.color: {
            if (!control.enabled)
                return "#CBD5E1"
            if (control.variant === "primary")
                return "#1D56A3"
            if (control.variant === "dangerSolid" || control.variant === "danger")
                return "#C53030"
            if (control.variant === "tab")
                return control.active ? "#1D56A3" : (control.hovered ? "#64748B" : "#94A3B8")
            return control.hovered ? "#334155" : "#64748B"
        }

        Behavior on color {
            ColorAnimation { duration: 110 }
        }
        Behavior on border.color {
            ColorAnimation { duration: 110 }
        }
    }

    contentItem: Text {
        id: labelItem
        text: control.text
        font: control.font
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
        color: {
            if (!control.enabled)
                return "#94A3B8"
            if (control.variant === "primary" || control.variant === "dangerSolid")
                return "#FFFFFF"
            if (control.variant === "danger")
                return "#C53030"
            if (control.variant === "tab" && control.active)
                return "#1D56A3"
            return "#1E293B"
        }
    }
}
