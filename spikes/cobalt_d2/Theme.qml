pragma Singleton
import QtQuick
QtObject {
 readonly property color canvas: "#F5F7FA"
 readonly property color surface: "#FFFFFF"
 readonly property color ink: "#111318"
 readonly property color muted: "#535861"
 readonly property color border: "#DCE0E5"
 readonly property color fieldEdge: "#788492"
 readonly property color accent: "#174DAB"
 readonly property color accentHover: "#103B86"
 readonly property color accentPressed: "#0D3273"
 readonly property color selection: "#EDF3FF"
 readonly property color shell: "#101114"
 readonly property color shellSelected: "#25334A"
 readonly property color shellHover: "#22252C"
 readonly property color onDark: "#EDF2FA"
 readonly property color mutedDark: "#C3CAD5"
 readonly property color darkFocus: "#90B9FF"
 readonly property color photoMatte: "#262D38"
 readonly property color success: "#176348"
 readonly property color successSoft: "#E4F2EB"
 readonly property color danger: "#992B39"
 readonly property color dangerSoft: "#FFF3F4"
 readonly property color dangerPressed: "#70202B"
 readonly property color warning: "#79520B"
 readonly property color warningSoft: "#FFF2D5"
 readonly property color disabled: "#E0E3E9"
 readonly property color disabledInk: "#535861"
 readonly property string family: Qt.platform.os === "windows" ? "Segoe UI" : Qt.application.font.family
 readonly property int s1: 4
 readonly property int s2: 8
 readonly property int s3: 12
 readonly property int s4: 16
 readonly property int s5: 20
 readonly property int s6: 24
 readonly property int s8: 32
 readonly property int controlRadius: 6
 readonly property int panelRadius: 10
 readonly property int controlHeight: 44
 readonly property int focusWidth: 3
 readonly property int bodySize: 14
 readonly property int smallSize: 12
 readonly property int captionSize: 10
 readonly property int headingSize: 24
 readonly property int titleSize: 32
 readonly property int pressMs: 80
 readonly property int hoverMs: 120
 readonly property int selectionMs: 90
 readonly property int tabMs: 160
 readonly property int workspaceMs: 200
 readonly property int panelMs: 240
 readonly property bool reducedMotion: motionPolicy.reducedMotion
 function duration(ms) { return reducedMotion ? 0 : ms }
}
