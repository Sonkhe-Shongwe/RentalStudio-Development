import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
Rectangle {
 implicitHeight: 34
 color: Theme.canvas
 radius: Theme.controlRadius
 RowLayout {
  anchors.fill: parent; anchors.leftMargin: Theme.s2; anchors.rightMargin: Theme.s2; spacing: Theme.s2
  Label { text: "ID"; Layout.preferredWidth: 48; color: Theme.muted; font.pixelSize: Theme.smallSize; font.weight: Font.DemiBold }
  Label { text: "MODEL"; Layout.fillWidth: true; Layout.minimumWidth: 0; color: Theme.muted; font.pixelSize: Theme.smallSize; font.weight: Font.DemiBold; elide: Text.ElideRight }
  Label { text: "RATE / DAY"; Layout.preferredWidth: 90; horizontalAlignment: Text.AlignRight; color: Theme.muted; font.pixelSize: Theme.smallSize; font.weight: Font.DemiBold }
  Label { text: "STATUS"; Layout.preferredWidth: 84; color: Theme.muted; font.pixelSize: Theme.smallSize; font.weight: Font.DemiBold }
 }
}
