import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
ApplicationWindow {
 id: win
 objectName: "cobaltWindow"
 width: 1500; height: 860; minimumWidth: 1024; minimumHeight: 660
 visible: true; color: Theme.canvas; title: "RENTinMOTION | Cobalt native component lab"
 property string workspace: "Vehicles"
 property bool tableMode: false
 property int selectedIndex: 0
 property int bookingStage: 0
 property bool sidebarExpanded: true
 readonly property bool reducedMotion: Theme.reducedMotion
 readonly property int panelDuration: Theme.duration(Theme.panelMs)
 readonly property var cars: catalogueRows
 property int cataloguePage: 0
 property int pageSize: 12
 readonly property int pageCount: Math.ceil(cars.length/pageSize)
 readonly property var pageCars: cars.slice(cataloguePage*pageSize,(cataloguePage+1)*pageSize)
 readonly property int catalogueCount: cars.length
 readonly property var currentCar: cars[selectedIndex]
 function navigate(target) { workspace=target; if(target==="Booking") bookingStage=0 }
 function money(rate) { return "R" + Number(rate).toLocaleString(Qt.locale("en_ZA"),"f",2) }
 RowLayout {
  anchors.fill: parent; spacing: 0
  RimSidebar { id: rail; objectName: "sidebar"; expanded: win.sidebarExpanded; compact: win.width<=1060; current: win.workspace; Layout.preferredWidth: animatedWidth; Layout.fillHeight: true; onNavigate: target => win.navigate(target); onExpandedChanged: win.sidebarExpanded=expanded }
  ColumnLayout {
   Layout.fillWidth: true; Layout.fillHeight: true; Layout.margins: win.width<=1060 ? Theme.s3 : Theme.s6; spacing: Theme.s3
   RowLayout {
    Layout.fillWidth: true
    ColumnLayout {
     Layout.fillWidth: true; spacing: Theme.s1
     Label { text: "COBALT / NATIVE COMPONENT LAB"; color: Theme.accent; font.pixelSize: Theme.captionSize; font.weight: Font.DemiBold }
     Label { text: win.workspace; color: Theme.ink; font.pixelSize: win.width<=1060 ? 28 : Theme.titleSize; font.weight: Font.DemiBold }
     Label { text: "Selected design direction · Fictional catalogue"; color: Theme.muted; font.pixelSize: Theme.smallSize }
    }
    Item { Layout.fillWidth: true }
    RimButton { text: "New rental"; Layout.preferredWidth: 144; Layout.alignment: Qt.AlignTop; onClicked: win.navigate("Booking") }
   }
   ScrollView {
    id: scroll
    Layout.fillWidth: true; Layout.fillHeight: true; clip: true
    contentWidth: availableWidth
    ColumnLayout {
     width: scroll.availableWidth; spacing: Theme.s3
     RowLayout {
      visible: win.workspace==="Overview" || win.workspace==="Vehicles"
      Layout.fillWidth: true; spacing: Theme.s2
      RimMetric { Layout.fillWidth: true; Layout.minimumWidth: 0; label: "Total vehicles"; value: String(win.cars.length); detail: "Pinned catalogue" }
      RimMetric { Layout.fillWidth: true; Layout.minimumWidth: 0; label: "Available"; value: String(win.cars.filter(c=>c.state==="Available").length); detail: "Fictional baseline" }
      RimMetric { Layout.fillWidth: true; Layout.minimumWidth: 0; label: "Active rentals"; value: String(win.cars.filter(c=>c.state==="Rented").length); detail: "Pinned rented units" }
     }
     RowLayout {
      visible: win.workspace==="Vehicles"
      Layout.fillWidth: true
      RimSelect { objectName: "presentationSelect"; Layout.preferredWidth: 140; purpose: "Presentation"; model: ["Gallery","Table"]; currentIndex: win.tableMode ? 1 : 0; onActivated: index => win.tableMode=index===1 }
      Item { Layout.fillWidth: true }
      RimButton { objectName: "previousPage"; text: "Previous"; variant: "secondary"; enabled: win.cataloguePage>0; onClicked: { win.cataloguePage--; win.selectedIndex=win.cataloguePage*win.pageSize } }
      Label { text: (win.cataloguePage+1)+" / "+win.pageCount; color: Theme.muted; font.pixelSize: Theme.smallSize }
      RimButton { objectName: "nextPage"; text: "Next"; variant: "secondary"; enabled: win.cataloguePage+1<win.pageCount; onClicked: { win.cataloguePage++; win.selectedIndex=win.cataloguePage*win.pageSize } }
     }
     RowLayout {
      visible: win.workspace==="Vehicles"
      Layout.fillWidth: true; spacing: Theme.s3
      ColumnLayout {
       Layout.fillWidth: true; Layout.alignment: Qt.AlignTop; spacing: Theme.s2
       GridLayout {
        visible: !win.tableMode
        Layout.fillWidth: true
        columns: win.width>=1380 ? 3 : 2
        rowSpacing: Theme.s2; columnSpacing: Theme.s2
        Repeater {
        model: win.pageCars
        delegate: RimVehicleCard {
         required property int index
         required property var modelData
         visible: !win.tableMode
         objectName: "card"+modelData.vid
         Layout.fillWidth: true; Layout.minimumWidth: 0; Layout.preferredHeight: win.width<=1060 ? 185 : 210
         vehicleId: modelData.vid; modelName: modelData.name; rate: win.money(modelData.rate); availability: modelData.state; photo: modelData.photo
         selected: win.selectedIndex===win.cataloguePage*win.pageSize+index
         onClicked: win.selectedIndex=win.cataloguePage*win.pageSize+index
        }
        }
       }
       Repeater {
        model: win.pageCars
        delegate: RimButton {
         required property int index; required property var modelData
         visible: win.tableMode; Layout.fillWidth: true; variant: "secondary"
         objectName: "row"+modelData.vid
         selectionEnabled: true
         selectedState: win.selectedIndex===win.cataloguePage*win.pageSize+index
         text: (win.selectedIndex===win.cataloguePage*win.pageSize+index ? "Selected · " : "")+modelData.vid+"  "+modelData.name+"  "+win.money(modelData.rate)+"  "+modelData.state
         onClicked: win.selectedIndex=win.cataloguePage*win.pageSize+index
        }
       }
      }
      RimInspector {
       id: inspector
       compact: win.width<=1060; Layout.preferredWidth: win.width<=1060 ? 248 : 308; Layout.preferredHeight: implicitHeight; Layout.alignment: Qt.AlignTop
       modelName: win.currentCar.name; vehicleId: win.currentCar.vid; rate: win.money(win.currentCar.rate); availability: win.currentCar.state; photo: win.currentCar.photo
       onReviewRequested: win.navigate("Booking")
       onReferenceRequested: { detail.returnFocus=inspector.referenceControl; detail.message=win.currentCar.creator+" · "+win.currentCar.licence+"\n"+win.currentCar.source+"\n"+win.currentCar.licenceUrl+"\n"+win.currentCar.modification+"\nModel reference, not an individual fictional unit."; detail.open() }
      }
     }
     RimPanel {
      visible: win.workspace==="Booking"; Layout.fillWidth: true; implicitHeight: bookingContent.implicitHeight+32
      ColumnLayout {
       id: bookingContent; anchors.fill: parent; anchors.margins: Theme.s4; spacing: Theme.s3
       Label { id: stageHeading; objectName: "bookingStageHeading"; activeFocusOnTab: false; text: win.bookingStage===0 ? "Booking details" : "Review the quote"; color: Theme.ink; font.pixelSize: Theme.headingSize; font.weight: Font.DemiBold }
       Label { text: win.currentCar.name+" · "+win.money(win.currentCar.rate)+" / day"; color: Theme.muted; wrapMode: Text.Wrap; Layout.fillWidth: true }
       RimField { id: days; objectName: "durationField"; label: "Duration (days)"; text: "3"; errorText: /^[0-9]+$/.test(text) && Number(text)>=1 && Number(text)<=365 ? "" : "Enter a whole number from 1 to 365 days."; enabled: win.bookingStage===0; Layout.fillWidth: true }
       RimNotice { Layout.fillWidth: true; message: days.invalid ? "Correct the duration before reviewing." : "Illustrative quote · "+win.money(Number(days.text)*win.currentCar.rate); error: days.invalid }
       RowLayout {
        RimButton { objectName: "quoteButton"; text: win.bookingStage===0 ? "Review quote" : "Edit details"; enabled: !days.invalid && win.currentCar.state==="Available"; onClicked: { win.bookingStage=1-win.bookingStage; stageHeading.forceActiveFocus(Qt.OtherFocusReason) } }
        RimButton { visible: win.bookingStage===1; text: "Preview receipt"; variant: "secondary"; onClicked: { detail.message="Not issued. Demonstration only. No record changed."; detail.open() } }
       }
      }
     }
     RimNotice { visible: win.workspace!=="Vehicles" && win.workspace!=="Booking"; Layout.fillWidth: true; message: "Component laboratory only. Existing operational controllers and persisted records are not connected." }
     RimPanel {
      Layout.fillWidth: true; implicitHeight: specimens.implicitHeight+32
      ColumnLayout {
       id: specimens; anchors.fill: parent; anchors.margins: Theme.s4; spacing: Theme.s2
       Label { text: "Component states"; font.pixelSize: Theme.headingSize; color: Theme.ink; font.weight: Font.DemiBold }
       Flow {
        Layout.fillWidth: true; spacing: Theme.s2
        RimButton { text: "Primary" } RimButton { text: "Secondary"; variant: "secondary" } RimButton { text: "Remove"; variant: "danger"; onClicked: { detail.message="Specimen only. No deletion is performed."; detail.open() } } RimButton { text: "Disabled"; enabled: false }
       }
       Flow { Layout.fillWidth: true; spacing: Theme.s2; RimStatus { status: "Available" } RimStatus { status: "Rented" } RimStatus { status: "Overdue" } RimStatus { status: "Returned" } }
       RimNotice { Layout.fillWidth: true; error: true; message: "Example error: write failed. No record changed." }
      }
     }
    }
   }
   Label { text: "Native Qt Quick · No storage writes · "+(Theme.reducedMotion ? "Reduced motion" : "Motion enabled"); color: Theme.muted; font.pixelSize: Theme.captionSize }
  }
 }
 RimDialog { id: detail; title: "Component review"; objectName: "detailDialog" }
}
