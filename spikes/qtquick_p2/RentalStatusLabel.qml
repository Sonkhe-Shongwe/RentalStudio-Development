import QtQuick
import QtQuick.Controls

// Display status only; C++ remains responsible for the rental lifecycle.
Rectangle {
    id: pill
    property string statusValue: ""
    readonly property bool activeRental: statusValue === "Active"
    readonly property bool returnedRental: statusValue === "Returned"
    DesignTokens { id: tokens }
    implicitWidth: Math.max(84, caption.implicitWidth + 22)
    implicitHeight: 28
    radius: 14
    color: activeRental ? tokens.cobaltSuccessSoft : returnedRental ? tokens.cobaltSelection :
           statusValue === "Archived" ? tokens.canvas : tokens.surface
    border.color: activeRental ? tokens.cobaltSuccess : tokens.cobaltBorder
    border.width: 1
    Accessible.role: Accessible.StaticText
    Accessible.name: statusValue + " rental status"
    Label {
        id: caption
        anchors.centerIn: parent
        text: pill.statusValue
        color: pill.activeRental ? tokens.cobaltSuccess :
               pill.returnedRental ? tokens.cobaltAccent : tokens.cobaltInk
        font.pixelSize: 12
        font.weight: Font.DemiBold
    }
}
