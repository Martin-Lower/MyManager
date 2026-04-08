import QtQuick
import QtQuick.Controls

Rectangle {
    id: button
    property string text: ""
    property color backgroundColor: "#0d6efd"  // 浅色主题蓝色
    property color hoverColor: "#0b5ed7"       // 深一点的蓝色
    property color textColor: "#ffffff"        // 白色文字

    width: text.length * 8 + 32
    height: 36
    radius: 4
    color: mouseArea.containsMouse ? hoverColor : backgroundColor

    Text {
        anchors.centerIn: parent
        text: button.text
        font.pixelSize: 13
        color: button.textColor
    }

    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        onClicked: {
            console.log("按钮被触发了")
            button.clicked()
        }
    }

    signal clicked()
}
