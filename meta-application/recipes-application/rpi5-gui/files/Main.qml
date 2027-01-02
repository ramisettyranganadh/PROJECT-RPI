import QtQuick
import QtQuick.Controls
import QtQuick.Window

ApplicationWindow {
    visible: true
    width: Screen.width
    height: Screen.height
    title: "Raspberry Pi 5 Platform Dashboard"

    Rectangle {
        anchors.fill: parent
        color: "#101827"

        Item {
            anchors.centerIn: parent
            width: 1280
            height: 720
            scale: Math.min(parent.width / width, parent.height / height)

            Column {
                anchors.centerIn: parent
                spacing: 25

                Text {
                    text: "Raspberry Pi 5"
                    color: "white"
                    font.pixelSize: 48
                    font.bold: true
                    anchors.horizontalCenter: parent.horizontalCenter
                }

                Text {
                    text: "Custom Yocto Linux Platform"
                    color: "#93c5fd"
                    font.pixelSize: 28
                    anchors.horizontalCenter: parent.horizontalCenter
                }

                Rectangle {
                    width: 450
                    height: 100
                    radius: 12
                    color: "#1e293b"

                    Text {
                        anchors.centerIn: parent
                        text: "System Mode: APPLICATION"
                        color: "#4ade80"
                        font.pixelSize: 25
                    }
                }

                Rectangle {
                    width: 450
                    height: 100
                    radius: 12
                    color: "#1e293b"

                    Text {
                        anchors.centerIn: parent
                        text: "Platform Software: RUNNING"
                        color: "#4ade80"
                        font.pixelSize: 25
                    }
                }
            }
        }
    }
}
