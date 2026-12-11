import QtQuick
import QtQuick.Controls
Rectangle {
 id: root
 property string message: ""
 property bool error: false
 property string tone: "info"
 readonly property string effectiveTone: error ? "error" : tone
 readonly property color foreground: effectiveTone === "error" ? Theme.danger : effectiveTone === "warning" ? Theme.warning : effectiveTone === "success" ? Theme.success : effectiveTone === "neutral" ? Theme.muted : Theme.accent
 implicitHeight: label.implicitHeight + Theme.s4
 radius: Theme.controlRadius
 color: effectiveTone === "error" ? Theme.dangerSoft : effectiveTone === "warning" ? Theme.warningSoft : effectiveTone === "success" ? Theme.successSoft : effectiveTone === "neutral" ? Theme.canvas : Theme.selection
 Label { id: label; anchors.fill: parent; anchors.margins: Theme.s2; text: root.message; color: root.foreground; font.family: Theme.family; font.pixelSize: Theme.smallSize; wrapMode: Text.Wrap }
}
