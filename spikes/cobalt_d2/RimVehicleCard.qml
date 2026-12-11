import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
Button {
 id: root
 property string vehicleId: ""
 property string modelName: ""
 property string rate: ""
 property string availability: ""
 property url photo
 property bool selected: false
 implicitHeight: 210
 activeFocusOnTab: true
 hoverEnabled: true
 Accessible.name: vehicleId + " " + modelName + " " + availability
 Accessible.checkable: true
 Accessible.checked: selected
 padding: Theme.s2
 background: Rectangle {
  color: root.selected ? Theme.selection : Theme.surface
  radius: Theme.panelRadius
  border.width: root.activeFocus ? Theme.focusWidth : root.selected ? 2 : 1
  border.color: root.activeFocus || root.selected ? Theme.accent : Theme.border
 }
 contentItem: ColumnLayout {
  spacing: Theme.s1
  Rectangle {
   Layout.fillWidth: true; Layout.fillHeight: true; Layout.minimumHeight: 60
   color: Theme.photoMatte; radius: Theme.controlRadius; clip: true
   Image { anchors.fill: parent; anchors.margins: Theme.s1; source: root.photo; fillMode: Image.PreserveAspectFit; sourceSize.width: 640; sourceSize.height: 480; asynchronous: true }
   Label { visible: root.selected; anchors.left: parent.left; anchors.top: parent.top; anchors.margins: 6; text: "SELECTED"; padding: 4; color: Theme.surface; font.pixelSize: Theme.captionSize; background: Rectangle { color: Theme.accent; radius: 3 } }
  }
  Label { text: "MODEL REFERENCE"; color: Theme.muted; font.pixelSize: Theme.captionSize }
  Label { text: root.modelName; font.pixelSize: 15; font.weight: Font.DemiBold; color: Theme.ink; Layout.fillWidth: true; elide: Text.ElideRight }
  RowLayout { Layout.fillWidth: true; Label { text: root.vehicleId + "  •  " + root.rate; color: Theme.muted; font.pixelSize: Theme.smallSize; Layout.fillWidth: true; elide: Text.ElideRight }; RimStatus { status: root.availability } }
 }
}
