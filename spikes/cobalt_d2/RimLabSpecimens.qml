import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
ColumnLayout {
 id: root
 // These are selected presentation specimens from the approved Lab contract.
 // No simulated writes, no SQL, no lifecycle controller or successful transaction.
 property int specimenIndex: 0
 property bool unavailable: false
 readonly property var specimens: [
  {stage:"READY",step:"1 / 5",action:"Preview 3 days",available:1,active:0,history:0,booked:0,contract:"Not issued"},
  {stage:"QUOTED",step:"2 / 5",action:"Confirm booking",available:1,active:0,history:0,booked:0,contract:"Not issued"},
  {stage:"ACTIVE",step:"3 / 5",action:"Return rental",available:0,active:1,history:0,booked:1350,contract:"R001 (sample)"},
  {stage:"RETURNED",step:"4 / 5",action:"Archive rental",available:1,active:0,history:1,booked:0,contract:"R001 (sample)"},
  {stage:"ARCHIVED",step:"5 / 5",action:"Retire vehicle",available:1,active:0,history:1,booked:0,contract:"R001 (sample, archived)"},
  {stage:"RETIRED",step:"Complete",action:"None",available:0,active:0,history:1,booked:0,contract:"R001 (sample, archived)"}
 ]
 readonly property var snapshot: specimens[specimenIndex]
 readonly property string stage: snapshot.stage
 readonly property int availableCount: unavailable ? -1 : snapshot.available
 readonly property int activeCount: unavailable ? -1 : snapshot.active
 readonly property int historyCount: unavailable ? -1 : snapshot.history
 readonly property real bookedValue: unavailable ? -1 : snapshot.booked
 spacing: Theme.s3
 RimNotice { Layout.fillWidth: true; message: "SQLITE LAB · Design specimens only. These snapshots describe the separate fictional sample database, not the main fleet. No database is connected to this component." }
 RimPanel {
  Layout.fillWidth: true; implicitHeight: navigation.implicitHeight+24
  ColumnLayout {
   id: navigation; anchors.fill: parent; anchors.margins: Theme.s3; spacing: Theme.s2
   Label { text: "Lifecycle state specimens"; font.pixelSize: Theme.headingSize; font.weight: Font.DemiBold; color: Theme.ink }
   RowLayout {
    Layout.fillWidth: true
    RimSelect { objectName: "labSpecimenSelect"; purpose: "Choose visual specimen"; Layout.fillWidth: true; model: root.specimens.map(s=>s.stage); currentIndex: root.specimenIndex; onActivated: index=>root.specimenIndex=index }
    RimButton { objectName: "labPrevious"; text: "Previous"; variant: "secondary"; enabled: root.specimenIndex>0; onClicked: root.specimenIndex-- }
    RimButton { objectName: "labNext"; text: "Next specimen"; variant: "secondary"; enabled: root.specimenIndex<5; onClicked: root.specimenIndex++ }
   }
   RowLayout {
    Layout.fillWidth: true
    Label { text: root.snapshot.step+" · "+root.stage; font.weight: Font.DemiBold; color: Theme.accent; Layout.fillWidth: true }
    RimButton { objectName: "labUnavailable"; text: root.unavailable?"Restore specimen":"Inspect unavailable"; variant: "secondary"; onClicked: root.unavailable=!root.unavailable }
   }
  }
 }
 RowLayout {
  visible: !root.unavailable; Layout.fillWidth: true; spacing: Theme.s2
  RimMetric { Layout.fillWidth: true; Layout.minimumWidth: 0; label: "Sample fleet"; value: "1"; detail: root.availableCount+" available" }
  RimMetric { Layout.fillWidth: true; Layout.minimumWidth: 0; label: "Active"; value: String(root.activeCount); detail: root.historyCount+" history" }
  RimMetric { Layout.fillWidth: true; Layout.minimumWidth: 0; label: "Active booked value"; value: "R"+root.bookedValue.toFixed(2); detail: "Not revenue" }
 }
 RimNotice { objectName: "labUnavailableNotice"; visible: root.unavailable; Layout.fillWidth: true; error: true; message: "Read unavailable. Counts and record details hidden. The real isolated Lab provides Retry Fleet, Rentals and Overview reads." }
 RimPanel {
  visible: !root.unavailable; Layout.fillWidth: true; implicitHeight: facts.implicitHeight+24
  ColumnLayout {
   id: facts; anchors.fill: parent; anchors.margins: Theme.s3; spacing: Theme.s2
   Label { text: "C001 · Toyota Corolla"; font.pixelSize: Theme.headingSize; font.weight: Font.DemiBold; color: Theme.ink; Layout.fillWidth: true }
   Label { text: root.stage==="RETIRED"?"Retired · Archived history retained":root.availableCount?"Available":"Unavailable"; color: Theme.muted; font.pixelSize: Theme.bodySize }
   Label { text: "Rental ID: "+root.snapshot.contract; color: Theme.ink; font.pixelSize: Theme.bodySize }
   Label { text: root.stage==="READY"?"Quote not yet previewed":"Sample quote R1350.00 · Not payment"; color: Theme.muted; font.pixelSize: Theme.bodySize }
   RimNotice { Layout.fillWidth: true; message: root.stage==="RETIRED"?"Complete specimen · archived history retained":"Eligible action in real Lab: "+root.snapshot.action+" (disabled in design specimen)" }
   Flow {
    Layout.fillWidth: true; spacing: Theme.s2
    Repeater {
     model: ["Preview 3 days","Confirm booking","Return rental","Archive rental","Retire vehicle"]
     delegate: RimButton { required property string modelData; text: modelData; variant: root.snapshot.action===modelData?"primary":"secondary"; enabled: false }
    }
   }
  }
 }
}
