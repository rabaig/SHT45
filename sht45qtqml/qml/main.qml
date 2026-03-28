import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

ApplicationWindow {
    visible: true
    width: 420
    height: 520
    title: "SHT45 Sensor"
    color: "#1a1a2e"

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 24

        // Title
        Text {
            Layout.alignment: Qt.AlignHCenter
            text: "SHT45 Sensor"
            color: "#ffffff"
            font.pixelSize: 26
            font.bold: true
        }

        // Connection status
        Row {
            Layout.alignment: Qt.AlignHCenter
            spacing: 8

            Rectangle {
                width: 12
                height: 12
                radius: 6
                color: sensor.connected ? "#00e676" : "#ff5252"
                anchors.verticalCenter: parent.verticalCenter
            }

            Text {
                text: sensor.connected ? "Connected  —  S/N: " + sensor.serialNumber
                                       : "Disconnected"
                color: "#aaaaaa"
                font.pixelSize: 13
            }
        }

        // Spacer
        Item { Layout.preferredHeight: 8 }

        // Value cards
        Repeater {
            model: [
                { label: "Temperature", value: sensor.temperature.toFixed(2), unit: "°C",  icon: "🌡" },
                { label: "Humidity",    value: sensor.humidity.toFixed(2),    unit: "%RH", icon: "💧" },
                { label: "Touch",       value: sensor.touch,                  unit: "",    icon: "👆" }
            ]

            delegate: Rectangle {
                Layout.alignment: Qt.AlignHCenter
                width: 320
                height: 80
                radius: 12
                color: "#16213e"
                border.color: "#0f3460"
                border.width: 1

                Row {
                    anchors {
                        left: parent.left
                        right: parent.right
                        verticalCenter: parent.verticalCenter
                        leftMargin: 20
                        rightMargin: 20
                    }

                    Text {
                        text: modelData.label
                        color: "#aaaaaa"
                        font.pixelSize: 15
                        anchors.verticalCenter: parent.verticalCenter
                        width: 130
                    }

                    Text {
                        text: modelData.value + (modelData.unit ? " " + modelData.unit : "")
                        color: "#e0e0e0"
                        font.pixelSize: 22
                        font.bold: true
                        anchors.verticalCenter: parent.verticalCenter
                        horizontalAlignment: Text.AlignRight
                        width: parent.width - 130
                    }
                }
            }
        }
    }
}
