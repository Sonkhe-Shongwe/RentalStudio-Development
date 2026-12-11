import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
Button {
 id: row
 property string vehicleId: ""
 property string modelName: ""
 property string rate: ""
 property string availability: ""
 property bool selectedState: false
 implicitHeight: Theme.controlHeight+4
 implicitWidth: 260
 padding: Theme.s2
 activeFocusOnTab: true
 hoverEnabled: true
 Accessible.name: vehicleId+" "+modelName+" "+rate+" "+availability
 Accessible.checkable: true
 Accessible.checked: selectedState
 background: Rectangle {
  color: row.selectedState || row.hovered || row.down ? Theme.selection : Theme.surface
  radius: Theme.controlRadius
  border.width: row.activeFocus ? Theme.focusWidth : row.selectedState ? 2 : 1
  border.color: row.activeFocus ? Theme.ink : row.selectedState ? Theme.accent : Theme.border
 }
 contentItem: RowLayout {
  spacing: Theme.s2
  Label { text: row.vehicleId; Layout.preferredWidth: 48; color: Theme.ink; font.pixelSize: Theme.smallSize; font.weight: row.selectedState ? Font.DemiBold : Font.Normal }
  Label { text: row.modelName; Layout.fillWidth: true; Layout.minimumWidth: 0; color: Theme.ink; font.pixelSize: Theme.bodySize; font.weight: row.selectedState ? Font.DemiBold : Font.Normal; elide: Text.ElideRight }
  Label { text: row.rate; Layout.preferredWidth: 90; color: Theme.ink; font.pixelSize: Theme.smallSize; horizontalAlignment: Text.AlignRight }
  RimStatus { status: row.availability; Layout.preferredWidth: 84 }
 }
}
