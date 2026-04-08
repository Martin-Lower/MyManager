import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: tabButton
    property string text: ""
    property bool isSelected: false

    Layout.preferredWidth: text.length * 8 + 32
    height: 48
    color: "transparent"

    // 选中状态的背景
    Rectangle {
        anchors.fill: parent
        anchors.margins: 6  // 增加边距
        radius: 8
        color: isSelected ? "#e3f2fd" : "transparent"
        border.width: isSelected ? 1 : 0
        border.color: isSelected ? "#0d6efd" : "transparent"
    }

    Text {
        anchors.centerIn: parent
        text: tabButton.text
        font.pixelSize: 13
        color: isSelected ? "#0d6efd" : "#6c757d"
        font.weight: isSelected ? Font.Medium : Font.Normal
    }

    MouseArea {
        anchors.fill: parent
        hoverEnabled: true

        onClicked: tabButton.clicked()
    }

    signal clicked()
}
