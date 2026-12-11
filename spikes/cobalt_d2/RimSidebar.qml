import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
Rectangle {
 id: root
 property bool expanded: true
 property bool compact: false
 property string current: "Vehicles"
 signal navigate(string page)
 property real animatedWidth: expanded ? (compact ? 180 : 236) : 76
 Behavior on animatedWidth { enabled: !Theme.reducedMotion; NumberAnimation { duration: Theme.panelMs; easing.type: Easing.OutCubic } }
 color: Theme.shell
 ColumnLayout {
  anchors.fill: parent; anchors.margins: root.expanded ? Theme.s3 : Theme.s2; spacing: Theme.s2
  Label { text: root.expanded ? "RENTinMOTION" : "R/M"; color: Theme.onDark; font.pixelSize: root.compact ? 15 : 18; font.weight: Font.DemiBold; Layout.fillWidth: true; elide: Text.ElideRight }
  Label { text: "COMPONENT LAB"; visible: root.expanded; font.pixelSize: Theme.captionSize; color: Theme.mutedDark; Layout.fillWidth: true }
  Item { Layout.preferredHeight: Theme.s3 }
  Repeater {
   model: ["Overview","Vehicles","Rentals","Booking","SQLite Lab"]
   delegate: Button {
    id: nav
    required property string modelData
    objectName: "nav"+modelData
    text: root.expanded ? modelData : modelData.slice(0,2)
    Accessible.name: modelData + " workspace"
    Accessible.checkable: true
    Accessible.checked: root.current === modelData
    activeFocusOnTab: true; hoverEnabled: true
    Layout.fillWidth: true; implicitHeight: Theme.controlHeight
    onClicked: root.navigate(modelData)
    background: Rectangle {
     radius: Theme.controlRadius; color: root.current === nav.modelData ? Theme.shellSelected : nav.hovered ? Theme.shellHover : "transparent"
     border.width: nav.activeFocus ? Theme.focusWidth : 0; border.color: Theme.darkFocus
     Rectangle { visible: root.current === nav.modelData; width: 3; height: 24; anchors.verticalCenter: parent.verticalCenter; color: Theme.darkFocus }
    }
    contentItem: RowLayout {
     spacing: Theme.s2
     Image { Layout.preferredWidth: 20; Layout.preferredHeight: 20; source: "qrc:/cobalt-icons/inverse/"+({"Overview":"layout-grid","Vehicles":"car-front","Rentals":"clipboard-list","Booking":"plus","SQLite Lab":"database"}[nav.modelData])+".svg"; fillMode: Image.PreserveAspectFit; Accessible.ignored: true }
     Label { visible: root.expanded; Layout.fillWidth: true; text: nav.modelData; color: Theme.onDark; font.pixelSize: Theme.bodySize; verticalAlignment: Text.AlignVCenter; elide: Text.ElideRight }
    }
   }
  }
  Item { Layout.fillHeight: true }
  Label { text: "FICTIONAL DEMO"; visible: root.expanded; color: Theme.mutedDark; font.pixelSize: Theme.captionSize }
  RimButton { objectName: "collapseButton"; text: root.expanded ? "Collapse" : "»"; Accessible.name: root.expanded ? "Collapse sidebar" : "Expand sidebar"; ToolTip.visible: hovered; ToolTip.text: Accessible.name; variant: "secondary"; darkSurface: true; Layout.fillWidth: true; leftPadding: 4; rightPadding: 4; onClicked: root.expanded = !root.expanded }
 }
}
