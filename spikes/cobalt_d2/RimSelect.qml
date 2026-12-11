import QtQuick
import QtQuick.Controls
ComboBox {
 id: control
 property string purpose: ""
 implicitHeight: Theme.controlHeight
 implicitWidth: 140
 leftPadding: Theme.s3
 rightPadding: Theme.s6
 activeFocusOnTab: true
 Accessible.name: purpose
 font.family: Theme.family
 font.pixelSize: Theme.bodySize
 background: Rectangle { radius: Theme.controlRadius; color: control.enabled ? Theme.surface : Theme.disabled; border.width: control.activeFocus ? Theme.focusWidth : 1; border.color: control.activeFocus ? Theme.accent : Theme.fieldEdge }
}
