import QtQuick
import QtQuick.Controls
import QtQuick.Window

ApplicationWindow {
    id: root
    visible: true
    width: Screen.width
    height: Screen.height
    title: "Raspberry Pi 5 Platform Dashboard"
    color: "#101827"

    // qmllint disable unqualified
    property var updateController: updater
    // qmllint enable unqualified

    Item {
        anchors.centerIn: parent
        width: 960
        height: 640
        scale: Math.min(parent.width / width, parent.height / height)

        Column {
            anchors.centerIn: parent
            width: 900
            spacing: 12

            Text {
                text: "Raspberry Pi 5"
                color: "white"
                font.pixelSize: 42
                font.bold: true
                anchors.horizontalCenter: parent.horizontalCenter
            }

            Text {
                text: "Custom Yocto Linux Platform"
                color: "#93c5fd"
                font.pixelSize: 25
                anchors.horizontalCenter: parent.horizontalCenter
            }

            Rectangle {
                width: parent.width
                height: 62
                radius: 10
                color: "#1e293b"

                Text {
                    anchors.centerIn: parent
                    text: "System Mode: APPLICATION"
                    color: "#4ade80"
                    font.pixelSize: 25
                }
            }

            Rectangle {
                width: parent.width
                height: 62
                radius: 10
                color: "#1e293b"

                Text {
                    anchors.centerIn: parent
                    text: "Platform Software: RUNNING"
                    color: "#4ade80"
                    font.pixelSize: 25
                }
            }

            Rectangle {
                id: touchTest
                width: parent.width
                height: 100
                radius: 10
                color: "#1e293b"

                property string touchText: "Touch test: tap this area"
                property real markerX: -1
                property real markerY: -1

                MultiPointTouchArea {
                    anchors.fill: parent
                    touchPoints: [TouchPoint { id: touchPoint }]

                    onPressed: {
                        touchTest.markerX = touchPoint.x
                        touchTest.markerY = touchPoint.y
                        touchTest.touchText = "Touch detected: "
                                + Math.round(touchPoint.x) + ", "
                                + Math.round(touchPoint.y)
                    }

                    onUpdated: {
                        touchTest.markerX = touchPoint.x
                        touchTest.markerY = touchPoint.y
                        touchTest.touchText = "Touch detected: "
                                + Math.round(touchPoint.x) + ", "
                                + Math.round(touchPoint.y)
                    }
                }

                Rectangle {
                    visible: touchTest.markerX >= 0
                    x: Math.max(0, Math.min(touchTest.markerX - width / 2,
                                             touchTest.width - width))
                    y: Math.max(0, Math.min(touchTest.markerY - height / 2,
                                             touchTest.height - height))
                    width: 18
                    height: 18
                    radius: 9
                    color: "#facc15"
                }

                Text {
                    anchors.centerIn: parent
                    text: touchTest.touchText
                    color: "white"
                    font.pixelSize: 22
                }
            }

            Rectangle {
                width: parent.width
                height: 122
                radius: 10
                color: "#1e293b"

                Column {
                    anchors.fill: parent
                    anchors.margins: 12
                    spacing: 5

                    Text {
                        text: "Dashboard update · installed " + root.updateController.installedVersion
                        color: "white"
                        font.pixelSize: 21
                    }

                    Text {
                        text: root.updateController.message
                        color: root.updateController.state === "error" ? "#fca5a5" : "#cbd5e1"
                        font.pixelSize: 17
                        elide: Text.ElideRight
                        width: parent.width
                    }

                    Row {
                        spacing: 10

                        Button {
                            text: "Check for updates"
                            enabled: !root.updateController.busy
                            onClicked: root.updateController.checkForUpdates()
                        }

                        Button {
                            text: "Install " + root.updateController.availableVersion
                            visible: root.updateController.updateAvailable
                            enabled: !root.updateController.busy
                            onClicked: root.updateController.installUpdate()
                        }
                    }
                }
            }
        }
    }
}
