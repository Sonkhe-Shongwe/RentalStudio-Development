import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
ColumnLayout {
 id: root
 property var cars: []
 property var contracts: []
 readonly property var active: contracts.filter(c=>c.status==="Active")
 readonly property var overdue: active.filter(c=>c.dueState==="Overdue")
 readonly property real bookedValue: active.reduce((sum,c)=>sum+c.total,0)
 signal reviewRentals()
 spacing: Theme.s3
 RowLayout {
  Layout.fillWidth: true; spacing: Theme.s2
  RimMetric { Layout.fillWidth: true; Layout.minimumWidth: 0; label: "Total fleet"; value: String(root.cars.length); detail: "Pinned catalogue" }
  RimMetric { Layout.fillWidth: true; Layout.minimumWidth: 0; label: "Available"; value: String(root.cars.filter(c=>c.state==="Available").length); detail: "Ready for rental" }
  RimMetric { Layout.fillWidth: true; Layout.minimumWidth: 0; label: "Active rentals"; value: String(root.active.length); detail: "Fictional contracts" }
  RimMetric { Layout.fillWidth: true; Layout.minimumWidth: 0; label: "Active booked value"; value: "R"+root.bookedValue.toLocaleString(Qt.locale("en_ZA"),"f",2); detail: "Not revenue" }
 }
 RimPanel {
  Layout.fillWidth: true; implicitHeight: priority.implicitHeight+32
  ColumnLayout {
   id: priority; anchors.fill: parent; anchors.margins: Theme.s4; spacing: Theme.s2
   Label { text: "Return attention"; font.pixelSize: Theme.headingSize; font.weight: Font.DemiBold; color: Theme.ink }
   Label { text: root.overdue.length?root.overdue[0].rentalId+" · "+root.overdue[0].model+" · "+root.overdue[0].daysOverdue+" days overdue":"No overdue contracts"; color: root.overdue.length?Theme.danger:Theme.success; font.pixelSize: Theme.bodySize; Layout.fillWidth: true; wrapMode: Text.Wrap }
   RimButton { text: "Open rental register"; objectName: "overviewRentals"; enabled: root.overdue.length>0; onClicked: root.reviewRentals() }
  }
 }
 Label { text: "Recent contracts · by start date"; font.pixelSize: Theme.headingSize; font.weight: Font.DemiBold; color: Theme.ink }
 Repeater {
  model: root.contracts
  delegate: RimRegisterRow {
   required property var modelData
   Layout.fillWidth: true; vehicleId: modelData.rentalId; modelName: modelData.model+" · "+modelData.start; rate: "R"+Number(modelData.total).toLocaleString(Qt.locale("en_ZA"),"f",2); availability: modelData.status
   onClicked: root.reviewRentals()
  }
 }
}
