import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Window

Window {
    id: dashboard
    width: 1280
    height: 800
    minimumWidth: 800
    minimumHeight: 480
    visible: true
    visibility: startFullscreen ? Window.FullScreen : Window.Windowed
    title: "Atmos"
    color: "#17232c"

    readonly property real scaleUnit: Math.max(0.76, Math.min(width / 1280, height / 800))
    readonly property real margin: Math.round(62 * scaleUnit)
    readonly property color paper: "#fff6e9"
    readonly property color muted: "#dfd8ce"
    readonly property color accent: "#f3bc90"
    property bool reduced: startReducedMotion
    property bool night: false
    property bool panelOpen: false
    property real phase: 0

    component Legend: Text {
        color: dashboard.muted
        font.pixelSize: Math.round(14 * dashboard.scaleUnit)
        font.letterSpacing: 1.5 * dashboard.scaleUnit
        font.capitalization: Font.AllUppercase
        font.weight: Font.DemiBold
    }

    component Readout: Text {
        color: dashboard.paper
        font.pixelSize: Math.round(28 * dashboard.scaleUnit)
    }

    component Action: Button {
        id: action
        property bool selected: false
        implicitWidth: Math.max(48, label.implicitWidth + 28 * dashboard.scaleUnit)
        implicitHeight: Math.max(44, 45 * dashboard.scaleUnit)
        padding: 0
        hoverEnabled: true
        background: Rectangle {
            radius: 6 * dashboard.scaleUnit
            color: action.down ? "#465155" : (action.selected ? "#394247" :
                   (action.hovered ? "#333c40" : "#272f33"))
            border.width: action.visualFocus || action.selected ? 2 : 1
            border.color: action.visualFocus ? dashboard.paper : (action.selected ? dashboard.accent : "#626767")
        }
        contentItem: Text {
            id: label
            text: action.text
            color: action.selected ? dashboard.accent : dashboard.paper
            font.pixelSize: Math.round(16 * dashboard.scaleUnit)
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
        }
    }

    component Zone: Column {
        required property string place
        required property string time
        spacing: Math.round(4 * dashboard.scaleUnit)
        Legend { text: parent.place }
        Readout { objectName: parent.place === "New York" ? "newYorkClock" : "hyderabadClock"; text: parent.time; font.pixelSize: Math.round(37 * dashboard.scaleUnit) }
    }

    NumberAnimation on phase {
        from: 0
        to: 6.2831853
        duration: 60000
        loops: Animation.Infinite
        running: true
        paused: !dashboard.visible || dashboard.visibility === Window.Minimized || !dashboard.active
                 || dashboard.reduced || dashboard.panelOpen
    }

    ShaderEffect {
        objectName: "weatherSky"
        anchors.fill: parent
        property real phase: dashboard.phase
        property real aspect: width / Math.max(1, height)
        property real night: dashboard.night ? 1 : 0
        Behavior on night {
            enabled: !dashboard.reduced
            NumberAnimation { duration: 440; easing.type: Easing.InOutQuad }
        }
        property int mode: atmosphere.condition
        fragmentShader: "qrc:/shaders/weather.frag.qsb"
    }

    Row {
        id: brand
        x: dashboard.margin
        y: dashboard.margin * 0.64
        spacing: 13 * dashboard.scaleUnit
        Item {
            width: 32 * dashboard.scaleUnit
            height: wordmark.height
            Column {
                anchors.centerIn: parent
                spacing: 3 * dashboard.scaleUnit
                Repeater {
                    model: [12, 20, 28, 33]
                    Rectangle {
                        required property int modelData
                        width: modelData * dashboard.scaleUnit
                        height: 2.5 * dashboard.scaleUnit
                        radius: height / 2
                        anchors.horizontalCenter: parent.horizontalCenter
                        color: dashboard.accent
                    }
                }
            }
        }
        Text {
            id: wordmark
            text: "ATMOS"
            font.pixelSize: 20 * dashboard.scaleUnit
            font.weight: Font.DemiBold
            font.letterSpacing: 5 * dashboard.scaleUnit
            color: dashboard.paper
        }
    }

    Action {
        id: displayButton
        enabled: !dashboard.panelOpen
        text: "Display"
        anchors.right: parent.right
        anchors.rightMargin: dashboard.margin
        anchors.verticalCenter: brand.verticalCenter
        onClicked: {
            dashboard.panelOpen = true
            closeButton.forceActiveFocus()
        }
    }

    Column {
        x: dashboard.margin
        y: dashboard.height * .253
        spacing: 0
        Row {
            spacing: 14 * dashboard.scaleUnit
            Rectangle {
                anchors.verticalCenter: parent.verticalCenter
                width: 32 * dashboard.scaleUnit
                height: 2 * dashboard.scaleUnit
                color: dashboard.accent
            }
            Legend { text: "Glasgow"; color: dashboard.paper }
        }
        Row {
            spacing: 12 * dashboard.scaleUnit
            Text {
                id: mainTime
                objectName: "primaryClock"
                text: clocks.primary
                color: dashboard.paper
                font.weight: Font.Light
                font.pixelSize: Math.round(155 * dashboard.scaleUnit)
                font.letterSpacing: -6 * dashboard.scaleUnit
            }
            Text {
                anchors.baseline: mainTime.baseline
                text: clocks.seconds
                color: dashboard.accent
                font.pixelSize: Math.round(53 * dashboard.scaleUnit)
                font.weight: Font.Light
            }
        }
        Readout { text: clocks.date }
        Item { width: 1; height: 24 * dashboard.scaleUnit }
        Legend { text: "Outdoor  \u00b7  Simulated"; color: dashboard.accent }
        Readout {
            text: atmosphere.outdoor + "   " + atmosphere.weatherSummary
            font.pixelSize: 33 * dashboard.scaleUnit
        }
        Text {
            color: dashboard.muted
            font.pixelSize: 18 * dashboard.scaleUnit
            text: "Feels like " + atmosphere.feelsLike + "    \u00b7    Wind " + atmosphere.wind
        }
    }

    Rectangle {
        id: rule
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: dashboard.margin
        anchors.bottom: footer.top
        anchors.bottomMargin: 18 * dashboard.scaleUnit
        height: 1
        color: "#66757979"
    }
    Item {
        id: footer
        x: dashboard.margin
        anchors.bottom: parent.bottom
        anchors.bottomMargin: dashboard.margin * .66
        width: parent.width - 2 * dashboard.margin
        height: Math.max(ny.height, inside.height)
        Zone { id: ny; place: "New York"; time: clocks.newYork }
        Zone { x: parent.width * .29; place: "Hyderabad"; time: clocks.hyderabad }
        Column {
            id: inside
            x: parent.width * .59
            spacing: 4 * dashboard.scaleUnit
            Legend { text: "Indoor  \u00b7  " + atmosphere.indoorStatus }
            Row {
                spacing: 12 * dashboard.scaleUnit
                Readout { id: temperature; objectName: "indoorTemperature"; text: atmosphere.indoor; font.pixelSize: 37 * dashboard.scaleUnit }
                Text {
                    anchors.baseline: temperature.baseline
                    color: dashboard.muted
                    font.pixelSize: 18 * dashboard.scaleUnit
                    text: atmosphere.humidity + " humidity"
                }
            }
        }
    }

    function dismissPanel() {
        panelOpen = false
        displayButton.forceActiveFocus()
    }
    Shortcut {
        sequence: "Escape"
        onActivated: {
            if (dashboard.panelOpen)
                dashboard.dismissPanel()
            else if (dashboard.visibility === Window.FullScreen)
                dashboard.showNormal()
        }
    }
    Shortcut {
        sequence: "F11"
        onActivated: dashboard.visibility === Window.FullScreen ? dashboard.showNormal() : dashboard.showFullScreen()
    }

    Rectangle {
        anchors.fill: parent
        visible: dashboard.panelOpen
        color: "#99090f13"
        MouseArea { anchors.fill: parent; onClicked: dashboard.dismissPanel() }
        Rectangle {
            id: panel
            objectName: "displayPanel"
            anchors.centerIn: parent
            width: Math.min(parent.width - 40, 540 * dashboard.scaleUnit)
            height: content.height + 2 * inset
            readonly property real inset: 25 * dashboard.scaleUnit
            radius: 14 * dashboard.scaleUnit
            color: "#20282c"
            border.color: "#637075"
            MouseArea { anchors.fill: parent }
            Column {
                id: content
                x: panel.inset
                y: panel.inset
                width: panel.width - 2 * panel.inset
                spacing: 12 * dashboard.scaleUnit
                Item {
                    width: parent.width
                    height: closeButton.height
                    Readout { text: "Display"; anchors.verticalCenter: parent.verticalCenter }
                    Action { id: closeButton; text: "Done"; anchors.right: parent.right; onClicked: dashboard.dismissPanel() }
                }
                Legend { text: "Simulated weather" }
                Flow {
                    width: parent.width
                    spacing: 6 * dashboard.scaleUnit
                    Repeater {
                        model: atmosphere.conditions
                        Action {
                            required property int index
                            required property string modelData
                            text: modelData
                            selected: atmosphere.condition === index
                            onClicked: atmosphere.selectCondition(index)
                        }
                    }
                }
                Legend { text: "Appearance" }
                Row {
                    spacing: 6 * dashboard.scaleUnit
                    Action { text: "Day"; selected: !dashboard.night; onClicked: dashboard.night = false }
                    Action { text: "Night"; selected: dashboard.night; onClicked: dashboard.night = true }
                }
                Legend { text: "Motion" }
                Row {
                    spacing: 6 * dashboard.scaleUnit
                    Action { text: "Animated"; selected: !dashboard.reduced; onClicked: dashboard.reduced = false }
                    Action { text: "Reduced"; selected: dashboard.reduced; onClicked: dashboard.reduced = true }
                }
                Action {
                    text: dashboard.visibility === Window.FullScreen ? "Leave fullscreen" : "Enter fullscreen"
                    onClicked: dashboard.visibility === Window.FullScreen ? dashboard.showNormal() : dashboard.showFullScreen()
                }
            }
        }
    }
}
