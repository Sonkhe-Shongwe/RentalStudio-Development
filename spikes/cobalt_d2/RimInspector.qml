import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
Rectangle {
 id: root
 property bool compact: false
 implicitHeight: content.implicitHeight + (compact ? 16 : 24)
 property string modelName: ""
 property string vehicleId: ""
 property string rate: ""
 property string availability: ""
 property url photo
 property alias referenceControl: referenceAction
 signal reviewRequested()
 signal referenceRequested()
 radius: Theme.panelRadius; color: Theme.shell
 ColumnLayout {
  id: content
  anchors.fill: parent; anchors.margins: root.compact ? Theme.s2 : Theme.s3; spacing: root.compact ? Theme.s1 : Theme.s2
  Label { text: "VEHICLE INSPECTOR"; color: Theme.mutedDark; font.pixelSize: Theme.captionSize }
  Rectangle { Layout.fillWidth: true; Layout.preferredHeight: root.compact ? 84 : 118; color: Theme.photoMatte; radius: Theme.controlRadius; Image { anchors.fill: parent; anchors.margins: 4; source: root.photo; fillMode: Image.PreserveAspectFit; sourceSize.width: 640; sourceSize.height: 480; asynchronous: true } }
  Label { text: root.modelName; color: Theme.onDark; font.pixelSize: root.compact ? 18 : 22; font.weight: Font.DemiBold; Layout.fillWidth: true; wrapMode: Text.Wrap }
  Label { text: root.vehicleId + " · Model reference only"; color: Theme.mutedDark; font.pixelSize: Theme.smallSize; Layout.fillWidth: true; wrapMode: Text.Wrap }
  RimStatus { status: root.availability }
  Label { text: root.rate; color: Theme.onDark; font.pixelSize: root.compact ? 24 : 27; font.weight: Font.DemiBold }
  RimButton { objectName: "reviewButton"; text: "Review booking"; darkSurface: true; enabled: root.availability === "Available"; Layout.fillWidth: true; onClicked: root.reviewRequested() }
  RimButton { id: referenceAction; objectName: "referenceButton"; text: "Reference details"; variant: "secondary"; darkSurface: true; Layout.fillWidth: true; onClicked: root.referenceRequested() }
 }
}
