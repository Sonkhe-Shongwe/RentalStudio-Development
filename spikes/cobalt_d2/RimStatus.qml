import QtQuick
import QtQuick.Controls
Rectangle {
 id: root
 property string status: "Available"
 readonly property bool good: status === "Available" || status === "Returned"
 readonly property bool bad: status === "Overdue" || status === "Failed"
 implicitHeight: 28; implicitWidth: label.implicitWidth + 20; radius: Theme.controlRadius
 color: good ? Theme.successSoft : bad ? Theme.dangerSoft : Theme.selection
 Label { id: label; anchors.centerIn: parent; text: root.status; color: root.good ? Theme.success : root.bad ? Theme.danger : Theme.accent; font.family: Theme.family; font.pixelSize: Theme.smallSize; font.weight: Font.DemiBold }
}
