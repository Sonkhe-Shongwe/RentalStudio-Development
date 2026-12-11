import QtQuick
import QtQuick.Controls
Rectangle {
 id: root
 property string message: ""
 property bool error: false
 implicitHeight: label.implicitHeight + Theme.s4
 radius: Theme.controlRadius
 color: error ? Theme.dangerSoft : Theme.selection
 Label { id: label; anchors.fill: parent; anchors.margins: Theme.s2; text: root.message; color: root.error ? Theme.danger : Theme.accent; font.pixelSize: Theme.smallSize; wrapMode: Text.Wrap }
}
