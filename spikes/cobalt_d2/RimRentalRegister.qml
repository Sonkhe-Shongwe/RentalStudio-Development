import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
ColumnLayout {
 id: root
 property var contracts: []
 property string statusFilter: "All"
 property alias query: search.text
 property string selectedId: ""
 readonly property var visibleRows: contracts.filter(c=>{
  const q=query.trim().slice(0,80).toLowerCase()
  return (!q||c.rentalId.toLowerCase().includes(q)||c.vehicleId.toLowerCase().includes(q))&&(statusFilter==="All"||c.status===statusFilter||(statusFilter==="History"&&c.status!=="Active")||(statusFilter==="Overdue"&&c.status==="Active"&&c.dueState==="Overdue")||(statusFilter==="DueToday"&&c.status==="Active"&&c.dueState==="DueToday"))
 })
 readonly property int visibleCount: visibleRows.length
 readonly property var selected: visibleRows.find(c=>c.rentalId===selectedId)||null
 signal review(string message, Item control)
 onVisibleRowsChanged: { if(!visibleRows.some(c=>c.rentalId===selectedId))selectedId="" }
 function money(value){return "R"+Number(value).toLocaleString(Qt.locale("en_ZA"),"f",2)}
 spacing: Theme.s3
 RimPanel {
  Layout.fillWidth: true; implicitHeight: filterRow.implicitHeight+24
  RowLayout {
   id: filterRow; anchors.fill: parent; anchors.margins: Theme.s3
   RimField { id: search; objectName: "rentalSearch"; label: "Rental or vehicle ID"; placeholder: "R001 or C002"; Layout.fillWidth: true; Layout.minimumWidth: 0 }
   RimSelect { purpose: "Rental lifecycle filter"; Layout.preferredWidth: 146; Layout.alignment: Qt.AlignBottom; model: ["All","Active","History","Returned","Archived","Overdue","DueToday"]; currentIndex: model.indexOf(root.statusFilter); onActivated: index=>root.statusFilter=textAt(index) }
  }
 }
 RowLayout {
  Layout.fillWidth: true; spacing: Theme.s3
  ColumnLayout {
   Layout.fillWidth: true; Layout.minimumWidth: 0; Layout.alignment: Qt.AlignTop; spacing: Theme.s2
   Label { text: root.visibleCount+" contracts · pinned 13 Nov 2026"; color: Theme.muted; font.pixelSize: Theme.smallSize }
   RimRegisterHeader { amountTitle: "TOTAL"; modelTitle: "VEHICLE"; Layout.fillWidth: true; visible: root.visibleCount>0 }
   Repeater {
    model: root.visibleRows
    delegate: RimRegisterRow {
     required property var modelData
     objectName: "contract"+modelData.rentalId
     Layout.fillWidth: true; Layout.minimumWidth: 0
     vehicleId: modelData.rentalId; modelName: modelData.vehicleId+" · "+modelData.model
     rate: root.money(modelData.total); availability: modelData.dueState==="Overdue"?"Overdue":modelData.status
     selectedState: root.selectedId===modelData.rentalId
     onClicked: root.selectedId=modelData.rentalId
    }
   }
   RimNotice { visible: root.visibleCount===0; Layout.fillWidth: true; message: "No matching contracts. Search only rental or vehicle IDs." }
  }
  Rectangle {
   color: Theme.shell; radius: Theme.panelRadius; Layout.preferredWidth: 248; Layout.alignment: Qt.AlignTop
   implicitHeight: detail.implicitHeight+24
   ColumnLayout {
    id: detail; anchors.fill: parent; anchors.margins: Theme.s3; spacing: Theme.s2
    Label { text: "CONTRACT INSPECTOR"; color: Theme.mutedDark; font.pixelSize: Theme.captionSize }
    Label { text: root.selected ? root.selected.rentalId+" · "+root.selected.model : "No contract selected"; color: Theme.onDark; font.pixelSize: 18; font.weight: Font.DemiBold; Layout.fillWidth: true; wrapMode: Text.Wrap }
    RimStatus { visible: !!root.selected; status: root.selected ? root.selected.status : "" }
    Label { visible: !!root.selected; text: root.selected ? "Start  "+root.selected.start+"\nExpected  "+root.selected.due+(root.selected.returned?"\nReturned  "+root.selected.returned:"") : ""; color: Theme.mutedDark; font.pixelSize: Theme.smallSize; Layout.fillWidth: true; wrapMode: Text.Wrap }
    Label { visible: !!root.selected; text: root.selected ? root.selected.days+" days · "+root.money(root.selected.rate)+" / day" : ""; color: Theme.onDark; font.pixelSize: Theme.smallSize; Layout.fillWidth: true; wrapMode: Text.Wrap }
    Label { visible: !!root.selected; text: root.selected ? root.money(root.selected.total) : ""; color: Theme.onDark; font.pixelSize: 24; font.weight: Font.DemiBold }
    Label { visible: !!root.selected&&root.selected.dueState==="Overdue"; text: root.selected ? root.selected.daysOverdue+" days overdue (pinned date)" : ""; color: "#FFC0C8"; font.pixelSize: Theme.smallSize; Layout.fillWidth: true; wrapMode: Text.Wrap }
    RimButton { id: receiptAction; objectName: "existingReceipt"; text: "View contract receipt"; variant: "secondary"; Layout.fillWidth: true; enabled: !!root.selected; onClicked: {
     const c=root.selected
     root.review("Existing fictional contract receipt: "+c.rentalId+"\n"+c.vehicleId+" · "+c.model+"\nStatus: "+c.status+"\nStart: "+c.start+"\nExpected return: "+c.due+"\nDuration: "+c.days+" days\nDaily rate: "+root.money(c.rate)+"\nBooked contract total: "+root.money(c.total)+"\nRead-only specimen. No new rental, payment or record change.",receiptAction)
    } }
    RimButton { id: returnAction; objectName: "returnReview"; text: "Review return"; darkSurface: true; Layout.fillWidth: true; enabled: !!root.selected&&root.selected.status==="Active"; onClicked: root.review("Return review: "+root.selected.rentalId+" · "+root.selected.vehicleId+"\nFictional rehearsal only. No record changed.",returnAction) }
    RimButton { id: archiveAction; objectName: "archiveReview"; text: "Review archive"; variant: "secondary"; Layout.fillWidth: true; enabled: !!root.selected&&root.selected.status==="Returned"; onClicked: root.review("Archive review: "+root.selected.rentalId+"\nFictional rehearsal only. No record changed.",archiveAction) }
    RimButton { objectName: "deleteReview"; text: "Delete unavailable"; variant: "secondary"; enabled: false; Layout.fillWidth: true }
   }
  }
 }
}
