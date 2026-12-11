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
 property bool quoteStale: false
 readonly property bool bookingEligible: currentCar!==null && currentCar.state==="Available" && !days.invalid
 readonly property bool quoteConfirmable: bookingStage===1 && !quoteStale && bookingEligible
 readonly property string expectedReturn: days.invalid ? "" : Qt.formatDate(new Date(2026,10,13+Number(days.text)),"yyyy-MM-dd")
 function discardQuote(){bookingStage=0;quoteStale=false}

 property bool sidebarExpanded: true
 readonly property bool reducedMotion: Theme.reducedMotion
 readonly property int panelDuration: Theme.duration(Theme.panelMs)
 readonly property var cars: catalogueRows
 property int cataloguePage: 0
 property int pageSize: 12
 property alias searchQuery: queryInput.text
 property string availabilityFilter: "All"
 property string categoryFilter: "All"
 property string sortMode: "Catalogue"
 readonly property var filteredCars: filteredCatalogue()
 readonly property int filteredCount: filteredCars.length
 readonly property int pageCount: Math.max(1,Math.ceil(filteredCount/pageSize))
 readonly property var pageCars: filteredCars.slice(cataloguePage*pageSize,(cataloguePage+1)*pageSize)
 readonly property int catalogueCount: cars.length
 readonly property var currentCar: selectedIndex>=0 && selectedIndex<cars.length ? cars[selectedIndex] : null
 readonly property string selectedId: currentCar ? currentCar.vid : ""
 function filteredCatalogue(){
  const q=searchQuery.trim().toLowerCase()
  const result=cars.filter(c=>(!q||c.vid.toLowerCase().includes(q)||c.name.toLowerCase().includes(q))&&(availabilityFilter==="All"||c.state===availabilityFilter)&&(categoryFilter==="All"||c.category===categoryFilter))
  if(sortMode==="Rate ascending")result.sort((a,b)=>a.rate-b.rate||a.vid.localeCompare(b.vid))
  if(sortMode==="Rate descending")result.sort((a,b)=>b.rate-a.rate||a.vid.localeCompare(b.vid))
  return result
 }
 function indexForId(id){
  for(let n=0;n<cars.length;n++)if(cars[n].vid===id)return n
  return -1
 }
 function selectVehicle(id){selectedIndex=indexForId(id)}
 function selectPage(p){
  cataloguePage=Math.max(0,Math.min(p,pageCount-1))
  const first=filteredCars[cataloguePage*pageSize]
  selectedIndex=first ? indexForId(first.vid) : -1
 }
 function reconcileSelection(){
  if(!filteredCars || !cars)return
  let n=-1
  for(let j=0;j<filteredCars.length;j++)if(filteredCars[j].vid===selectedId){n=j;break}
  if(n>=0)cataloguePage=Math.floor(n/pageSize)
  else selectPage(0)
 }
 onFilteredCarsChanged: reconcileSelection()
 Component.onCompleted: reconcileSelection()
 function navigate(target) { workspace=target; if(target==="Booking") discardQuote() }
 onWorkspaceChanged: if(scroll.contentItem) scroll.contentItem.contentY=0
 onActiveFocusItemChanged: Qt.callLater(scroll.revealFocus)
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
     Label { text: win.workspace==="SQLite Lab" ? "Separate fictional Lab · Read-only specimens" : "Selected design direction · Fictional catalogue"; color: Theme.muted; font.pixelSize: Theme.smallSize }
    }
    Item { Layout.fillWidth: true }
    RimButton { objectName: "newRentalGlobal"; text: "New rental"; visible: win.workspace!=="SQLite Lab"; Layout.preferredWidth: 144; Layout.alignment: Qt.AlignTop; enabled: win.currentCar!==null && win.currentCar.state==="Available"; onClicked: win.navigate("Booking") }
   }
   ScrollView {
    id: scroll; objectName: "workspaceScroll"
    Layout.fillWidth: true; Layout.fillHeight: true; clip: true
    ScrollBar.vertical.policy: ScrollBar.AsNeeded
    contentWidth: availableWidth
    function revealFocus() {
     const target=win.activeFocusItem
     const flick=scroll.contentItem
     if(!target || !flick || !target.visible || !target.enabled)return
     let ancestor=target
     while(ancestor && ancestor!==workspaceContent)ancestor=ancestor.parent
     if(ancestor!==workspaceContent)return
     const top=target.mapToItem(flick.contentItem,0,0).y
     const bottom=target.mapToItem(flick.contentItem,0,target.height).y
     const margin=Theme.s2
     let next=flick.contentY
     if(top<next+margin)next=top-margin
     else if(bottom>next+flick.height-margin)next=bottom-flick.height+margin
     const minY=flick.originY
     const maxY=minY+Math.max(0,flick.contentHeight-flick.height)
     flick.contentY=Math.max(minY,Math.min(maxY,next))
    }
    ColumnLayout {
     id: workspaceContent
     width: scroll.availableWidth; spacing: Theme.s3
     RowLayout {
      visible: win.workspace==="Vehicles" && win.width>1060
      Layout.fillWidth: true; spacing: Theme.s2
      RimMetric { Layout.fillWidth: true; Layout.minimumWidth: 0; label: "Total vehicles"; value: String(win.cars.length); detail: "Pinned catalogue" }
      RimMetric { Layout.fillWidth: true; Layout.minimumWidth: 0; label: "Available"; value: String(win.cars.filter(c=>c.state==="Available").length); detail: "Fictional baseline" }
      RimMetric { Layout.fillWidth: true; Layout.minimumWidth: 0; label: "Active rentals"; value: String(win.cars.filter(c=>c.state==="Rented").length); detail: "Pinned rented units" }
     }
     RimPanel {
      visible: win.workspace==="Vehicles"; Layout.fillWidth: true
      implicitHeight: filters.implicitHeight+24
      ColumnLayout {
       id: filters; anchors.fill: parent; anchors.margins: Theme.s3; spacing: Theme.s2
       RimField { id: queryInput; objectName: "fleetSearch"; label: "Find vehicle"; placeholder: "ID or make / model"; Layout.fillWidth: true; text: "" }
       RowLayout {
        Layout.fillWidth: true; spacing: Theme.s2
        RimSelect { objectName: "availabilityFilter"; purpose: "Availability"; Layout.fillWidth: true; Layout.minimumWidth: 0; model: ["All","Available","Rented"]; currentIndex: model.indexOf(win.availabilityFilter); onActivated: index=>win.availabilityFilter=textAt(index) }
        RimSelect { objectName: "categoryFilter"; purpose: "Vehicle category"; Layout.fillWidth: true; Layout.minimumWidth: 0; model: ["All","Car","Motorcycle"]; currentIndex: model.indexOf(win.categoryFilter); onActivated: index=>win.categoryFilter=textAt(index) }
        RimSelect { objectName: "sortFilter"; purpose: "Sort vehicles"; Layout.fillWidth: true; Layout.minimumWidth: 0; model: ["Catalogue","Rate ascending","Rate descending"]; currentIndex: model.indexOf(win.sortMode); onActivated: index=>win.sortMode=textAt(index) }
        RimButton { text: "Reset"; objectName: "resetFilters"; variant: "secondary"; onClicked: { win.searchQuery=""; win.availabilityFilter="All"; win.categoryFilter="All"; win.sortMode="Catalogue" } }
       }
      }
     }
     RowLayout {
      visible: win.workspace==="Vehicles"
      Layout.fillWidth: true
      RimSelect { objectName: "presentationSelect"; Layout.preferredWidth: 140; purpose: "Presentation"; model: ["Gallery","Table"]; currentIndex: win.tableMode ? 1 : 0; onActivated: index => win.tableMode=index===1 }
      Label { text: win.filteredCount+" of "+win.catalogueCount; color: Theme.muted; font.pixelSize: Theme.smallSize }
      Item { Layout.fillWidth: true }
      RimButton { objectName: "previousPage"; text: "Previous"; variant: "secondary"; enabled: win.cataloguePage>0; onClicked: win.selectPage(win.cataloguePage-1) }
      Label { text: (win.cataloguePage+1)+" / "+win.pageCount; color: Theme.muted; font.pixelSize: Theme.smallSize }
      RimButton { objectName: "nextPage"; text: "Next"; variant: "secondary"; enabled: win.cataloguePage+1<win.pageCount; onClicked: win.selectPage(win.cataloguePage+1) }
     }
     RowLayout {
      visible: win.workspace==="Vehicles"
      Layout.fillWidth: true; spacing: Theme.s3
      ColumnLayout {
       Layout.fillWidth: true; Layout.minimumWidth: 0; Layout.alignment: Qt.AlignTop; spacing: Theme.s2
       RimPanel {
        objectName: "emptyFleet"; visible: win.filteredCount===0
        Layout.fillWidth: true; implicitHeight: 144
        ColumnLayout {
         anchors.fill: parent; anchors.margins: Theme.s4; spacing: Theme.s2
         Label { text: "No matching vehicles"; font.pixelSize: Theme.headingSize; font.weight: Font.DemiBold; color: Theme.ink; Layout.fillWidth: true; wrapMode: Text.Wrap }
         Label { text: "Change the search or filters to find a vehicle."; color: Theme.muted; font.pixelSize: Theme.smallSize; Layout.fillWidth: true; wrapMode: Text.Wrap }
         Item { Layout.fillHeight: true }
        }
       }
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
         Layout.fillWidth: true; Layout.minimumWidth: 0; Layout.maximumWidth: 360; Layout.preferredHeight: win.width<=1060 ? 185 : 210
         vehicleId: modelData.vid; modelName: modelData.name; rate: win.money(modelData.rate); availability: modelData.state; photo: modelData.photo
         selected: win.selectedId===modelData.vid
         onClicked: win.selectVehicle(modelData.vid)
        }
        }
       }
       RimRegisterHeader { visible: win.tableMode && win.filteredCount>0; Layout.fillWidth: true; Layout.minimumWidth: 0 }
       Repeater {
        model: win.pageCars
        delegate: RimRegisterRow {
         required property var modelData
         visible: win.tableMode; Layout.fillWidth: true; Layout.minimumWidth: 0
         objectName: "row"+modelData.vid
         selectedState: win.selectedId===modelData.vid
         vehicleId: modelData.vid; modelName: modelData.name; rate: win.money(modelData.rate); availability: modelData.state
         onClicked: win.selectVehicle(modelData.vid)
        }
       }
      }
      RimInspector {
       id: inspector
       compact: win.width<=1060; Layout.preferredWidth: win.width<=1060 ? 248 : 308; Layout.preferredHeight: implicitHeight; Layout.alignment: Qt.AlignTop
       modelName: win.currentCar ? win.currentCar.name : ""; vehicleId: win.selectedId; rate: win.currentCar ? win.money(win.currentCar.rate) : ""; availability: win.currentCar ? win.currentCar.state : ""; photo: win.currentCar ? win.currentCar.photo : ""
       onReviewRequested: win.navigate("Booking")
       onReferenceRequested: { detail.returnFocus=inspector.referenceControl; detail.message=win.currentCar.creator+" · "+win.currentCar.licence+"\n"+win.currentCar.source+"\n"+win.currentCar.licenceUrl+"\n"+win.currentCar.modification+"\nModel reference, not an individual fictional unit."; detail.open() }
      }
     }
     RimOverview { visible: win.workspace==="Overview"; Layout.fillWidth: true; cars: win.cars; contracts: contractRows; onReviewRentals: { win.navigate("Rentals"); rentalRegister.statusFilter="Active"; rentalRegister.query=""; rentalRegister.selectedId="R001" } }
     RimRentalRegister { id: rentalRegister; objectName: "rentalRegister"; visible: win.workspace==="Rentals"; Layout.fillWidth: true; contracts: contractRows; onReview: (message,control)=>{ detail.returnFocus=control; detail.message=message; detail.open() } }
     RimPanel {
      visible: win.workspace==="Booking"; Layout.fillWidth: true; implicitHeight: bookingContent.implicitHeight+32
      ColumnLayout {
       id: bookingContent; anchors.fill: parent; anchors.margins: Theme.s4; spacing: Theme.s3
       Label { id: stageHeading; objectName: "bookingStageHeading"; activeFocusOnTab: false; text: win.bookingStage===0 ? "Booking details" : "Review the quote"; color: Theme.ink; font.pixelSize: Theme.headingSize; font.weight: Font.DemiBold }
       Label { text: win.currentCar ? win.currentCar.name+" · "+win.money(win.currentCar.rate)+" / day" : "Select an available vehicle in Vehicles."; color: Theme.muted; wrapMode: Text.Wrap; Layout.fillWidth: true }
       RowLayout {
        Layout.fillWidth: true; spacing: Theme.s2
        RimField { objectName: "fictionalCustomer"; label: "Fictional customer (fixed)"; text: "Fictional Demo Session"; enabled: false; Layout.fillWidth: true; Layout.minimumWidth: 0 }
        RimField { objectName: "fictionalPhone"; label: "Fictional contact (fixed)"; text: "0000000000"; enabled: false; Layout.fillWidth: true; Layout.minimumWidth: 0 }
       }
       RimField { id: days; objectName: "durationField"; label: "Duration (days)"; text: "3"; errorText: /^[0-9]+$/.test(text) && Number(text)>=1 && Number(text)<=365 ? "" : "Enter a whole number from 1 to 365 days."; enabled: win.bookingStage===0; Layout.fillWidth: true }
       Label { objectName: "expectedReturn"; text: win.expectedReturn ? "Expected return: "+win.expectedReturn+" · Pinned start: 2026-11-13" : "Expected return unavailable"; color: Theme.muted; font.pixelSize: Theme.smallSize; Layout.fillWidth: true; wrapMode: Text.Wrap }
       RimNotice { objectName: "quoteNotice"; Layout.fillWidth: true; message: win.quoteStale ? "Quote changed. Preview again. No rental confirmed." : days.invalid ? "Correct the duration before reviewing." : !win.bookingEligible ? "Select an available vehicle before reviewing." : "Illustrative quote · "+win.money(Number(days.text)*win.currentCar.rate)+" · Not payment"; tone: win.quoteStale ? "warning" : "info"; error: !win.quoteStale && (days.invalid || !win.bookingEligible) }
       RowLayout {
        RimButton { objectName: "quoteButton"; text: win.bookingStage===0 ? "Review quote" : "Edit details"; enabled: win.bookingStage===1 || win.bookingEligible; onClicked: { if(win.bookingStage===1)win.discardQuote();else { win.quoteStale=false;win.bookingStage=1 } stageHeading.forceActiveFocus(Qt.OtherFocusReason) } }
        RimButton { id: receiptAction; objectName: "receiptAction"; visible: win.bookingStage===1; enabled: win.quoteConfirmable; text: "Preview receipt"; variant: "secondary"; onClicked: { detail.returnFocus=receiptAction; detail.message="Not issued. Demonstration only. No record changed."; detail.open() } }
        RimButton { id: failedAction; objectName: "failedAction"; visible: win.bookingStage===1; enabled: win.quoteConfirmable; text: "Rehearse failed write"; variant: "secondary"; onClicked: { detail.returnFocus=failedAction; detail.message="Rehearsed write failure. No record changed."; detail.open() } }
       }
       Flow {
        Layout.fillWidth: true; spacing: Theme.s2
        RimButton { id: confirmReview; objectName: "confirmReview"; text: "Review confirmation"; visible: win.bookingStage===1; enabled: win.quoteConfirmable; onClicked: { detail.returnFocus=confirmReview;detail.message="Confirmation specimen: "+win.selectedId+" · "+win.money(Number(days.text)*win.currentCar.rate)+" · Return "+win.expectedReturn+"\nThis laboratory cannot commit a booking. No record changed.";detail.open() } }
        RimButton { objectName: "staleReview"; text: "Inspect stale quote"; variant: "secondary"; visible: win.bookingStage===1; enabled: win.quoteConfirmable; onClicked: { win.quoteStale=true;stageHeading.forceActiveFocus(Qt.OtherFocusReason) } }
        RimButton { objectName: "cancelQuote"; text: "Cancel review"; variant: "secondary"; visible: win.bookingStage===1; onClicked: { win.discardQuote();stageHeading.forceActiveFocus(Qt.OtherFocusReason) } }
       }
      }
     }
     RimLabSpecimens { id: labStates; objectName: "labStates"; visible: win.workspace==="SQLite Lab"; Layout.fillWidth: true }
     RimPanel {
      visible: win.workspace==="SQLite Lab"; Layout.fillWidth: true; implicitHeight: specimens.implicitHeight+32
      ColumnLayout {
       id: specimens; anchors.fill: parent; anchors.margins: Theme.s4; spacing: Theme.s2
       Label { text: "Component states"; font.pixelSize: Theme.headingSize; color: Theme.ink; font.weight: Font.DemiBold }
       Flow {
        Layout.fillWidth: true; spacing: Theme.s2
        RimButton { text: "Primary" } RimButton { text: "Secondary"; variant: "secondary" } RimButton { text: "Remove"; variant: "danger"; onClicked: { detail.message="Specimen only. No deletion is performed."; detail.open() } } RimButton { text: "Disabled"; enabled: false }
       }
       Flow { Layout.fillWidth: true; spacing: Theme.s2; RimStatus { status: "Available" } RimStatus { status: "Rented" } RimStatus { status: "Overdue" } RimStatus { status: "Returned" } }
       RimNotice { Layout.fillWidth: true; tone: "neutral"; message: "Loading specimen: waiting for a read result; no values shown." }
        RimNotice { Layout.fillWidth: true; tone: "warning"; message: "Warning specimen: review is stale; confirmation unavailable." }
        RimNotice { Layout.fillWidth: true; tone: "success"; message: "Success specimen: a completed read can be shown only after a verified result." }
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
