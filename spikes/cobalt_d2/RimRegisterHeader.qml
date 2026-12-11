import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
Rectangle {
 id: root
 property string amountTitle: "RATE / DAY"
 property string modelTitle: "MODEL"
 implicitHeight: 34
 color: Theme.canvas
 radius: Theme.controlRadius
 RowLayout {
  anchors.fill: parent; anchors.leftMargin: Theme.s2; anchors.rightMargin: Theme.s2; spacing: Theme.s2
  Label { text: "ID"; Layout.preferredWidth: 48; color: Theme.muted; font.pixelSize: Theme.smallSize; font.weight: Font.DemiBold }
  Label { text: root.modelTitle; Layout.fillWidth: true; Layout.minimumWidth: 0; color: Theme.muted; font.pixelSize: Theme.smallSize; font.weight: Font.DemiBold; elide: Text.ElideRight }
  Label { text: root.amountTitle; Layout.preferredWidth: 90; horizontalAlignment: Text.AlignRight; color: Theme.muted; font.pixelSize: Theme.smallSize; font.weight: Font.DemiBold }
  Label { text: "STATUS"; Layout.preferredWidth: 84; color: Theme.muted; font.pixelSize: Theme.smallSize; font.weight: Font.DemiBold }
 }
}
