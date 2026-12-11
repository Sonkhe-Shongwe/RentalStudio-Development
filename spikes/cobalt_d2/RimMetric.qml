import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
Rectangle {
 id: root
 property string label: ""
 property string value: ""
 property string detail: ""
 implicitHeight: 100; implicitWidth: 170
 radius: Theme.panelRadius; color: Theme.surface; border.color: Theme.border
 ColumnLayout {
  anchors.fill: parent; anchors.margins: Theme.s3; spacing: Theme.s1
  Label { text: root.label; color: Theme.muted; font.pixelSize: Theme.smallSize; Layout.fillWidth: true; elide: Text.ElideRight }
  Label { text: root.value; color: Theme.ink; font.pixelSize: 27; font.weight: Font.DemiBold; Layout.fillWidth: true; elide: Text.ElideRight }
  Label { text: root.detail; color: Theme.muted; font.pixelSize: Theme.captionSize; Layout.fillWidth: true; elide: Text.ElideRight }
 }
}
