import QtQuick
import QtQuick.Controls
Dialog {
 id: root
 property string message: ""
 property Item returnFocus: null
 modal: true
 focus: true
 closePolicy: Popup.CloseOnEscape
 standardButtons: Dialog.Close
 width: Math.min(460, parent.width - 32)
 anchors.centerIn: parent
 onClosed: if (returnFocus) returnFocus.forceActiveFocus(Qt.OtherFocusReason)
 background: Rectangle { color: Theme.surface; radius: Theme.panelRadius; border.color: Theme.fieldEdge }
 contentItem: TextEdit { text: root.message; color: Theme.ink; font.pixelSize: Theme.bodySize; wrapMode: TextEdit.Wrap; readOnly: true; selectByMouse: true; textFormat: TextEdit.PlainText; padding: Theme.s3 }
}
