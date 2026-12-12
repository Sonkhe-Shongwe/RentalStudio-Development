import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// No custom key handlers: cursor, Tab and selection remain Qt-native.
TextField {
    property string fieldPurpose: ""
    property bool cobaltStyle: false
    activeFocusOnTab: true
    Layout.minimumHeight: 44
    leftPadding: 12
    rightPadding: 12
    DesignTokens { id: fieldTokens }
    // Do not inherit the platform's often very pale placeholder palette.
    // Keep disabled fields visually distinct; no change to editable text.
    placeholderTextColor: enabled ? fieldTokens.secondaryText : fieldTokens.disabledInk
    background: Rectangle {
        radius: parent.cobaltStyle ? 6 : 8
        color: fieldTokens.surface
        border.color: parent.activeFocus
            ? (parent.cobaltStyle ? fieldTokens.cobaltAccent : fieldTokens.navy)
            : (parent.enabled ? fieldTokens.inputBorder : fieldTokens.border)
        border.width: parent.activeFocus ? (parent.cobaltStyle ? 3 : 2) : 1
    }
    Accessible.name: fieldPurpose
}
