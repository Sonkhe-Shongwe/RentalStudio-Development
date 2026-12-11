import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
ColumnLayout {
 id: root
 property string label: ""
 property string errorText: ""
 property alias placeholder: field.placeholderText
 property alias text: field.text
 property alias input: field
 property bool invalid: errorText.length > 0
 spacing: Theme.s1
 Label { text: root.label; color: Theme.ink; font.family: Theme.family; font.pixelSize: Theme.smallSize; font.weight: Font.DemiBold }
 TextField {
  id: field
  Layout.fillWidth: true
  implicitHeight: Theme.controlHeight
  padding: Theme.s3
  activeFocusOnTab: true
  color: Theme.ink
  font.family: Theme.family
  font.pixelSize: Theme.bodySize
  Accessible.name: root.label
  Accessible.description: root.errorText
  background: Rectangle {
   radius: Theme.controlRadius; color: !field.enabled ? Theme.disabled : root.invalid ? Theme.dangerSoft : Theme.surface
   border.width: field.activeFocus ? Theme.focusWidth : 1
   border.color: field.activeFocus ? Theme.accent : root.invalid ? Theme.danger : Theme.fieldEdge
  }
 }
 Label { visible: root.invalid; text: root.errorText; color: Theme.danger; font.pixelSize: Theme.smallSize; wrapMode: Text.Wrap; Layout.fillWidth: true }
}
