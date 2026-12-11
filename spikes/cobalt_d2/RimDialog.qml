import QtQuick
import QtQuick.Controls
Dialog {
 id: root
 property string message: ""
 property Item returnFocus: null
 modal: true
 focus: true
 closePolicy: Popup.CloseOnEscape
 padding: Theme.s4
 header: Label { text: root.title; padding: Theme.s4; color: Theme.ink; font.family: Theme.family; font.pixelSize: 18; font.weight: Font.DemiBold; wrapMode: Text.Wrap }
 footer: Item {
  implicitHeight: Theme.controlHeight + Theme.s4
  RimButton { id: closeAction; objectName: "detailClose"; text: "Close"; anchors.right: parent.right; anchors.rightMargin: Theme.s4; anchors.verticalCenter: parent.verticalCenter; onClicked: root.close() }
 }
 onOpened: closeAction.forceActiveFocus(Qt.OtherFocusReason)
 width: Math.min(460, parent.width - 32)
 anchors.centerIn: parent
 onClosed: if (returnFocus) returnFocus.forceActiveFocus(Qt.OtherFocusReason)
 background: Rectangle { color: Theme.surface; radius: Theme.panelRadius; border.color: Theme.fieldEdge }
 contentItem: TextEdit { text: root.message; color: Theme.ink; font.family: Theme.family; font.pixelSize: Theme.bodySize; wrapMode: TextEdit.Wrap; readOnly: true; selectByMouse: true; textFormat: TextEdit.PlainText; padding: Theme.s3 }
}
