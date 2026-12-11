import QtQuick
import QtQuick.Controls
Button {
 id: control
 property string variant: "primary"
 property bool darkSurface: false
 readonly property color fillColor: !enabled ? Theme.disabled : variant === "danger" ? (down || hovered ? Theme.dangerPressed : Theme.danger) : variant === "secondary" ? (down || hovered ? Theme.selection : Theme.surface) : (down ? Theme.accentPressed : hovered ? Theme.accentHover : Theme.accent)
 implicitHeight: Theme.controlHeight
 leftPadding: Theme.s4
 rightPadding: Theme.s4
 hoverEnabled: true
 activeFocusOnTab: true
 font.family: Theme.family
 font.pixelSize: Theme.bodySize
 font.weight: Font.DemiBold
 Accessible.name: text
 background: Rectangle {
  radius: Theme.controlRadius
  color: control.fillColor
  border.width: control.activeFocus ? Theme.focusWidth : 1
  border.color: control.activeFocus ? (control.darkSurface ? Theme.darkFocus : Theme.accent) : control.variant === "secondary" ? Theme.fieldEdge : control.fillColor
  Behavior on color { enabled: !Theme.reducedMotion; ColorAnimation { duration: control.down ? Theme.pressMs : Theme.hoverMs; easing.type: Easing.OutCubic } }
 }
 contentItem: Text {
  text: control.text; font: control.font
  color: !control.enabled ? Theme.disabledInk : control.variant === "secondary" ? Theme.ink : Theme.surface
  horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter; elide: Text.ElideRight
 }
}
