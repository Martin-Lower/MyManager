import QtQuick
import QtQuick.Controls

Rectangle {
    id: textField
    property string placeholderText: ""
    property alias text: input.text
    property alias font: input.font
    property int fieldHeight: 36  // 默认高度

    height: fieldHeight
    radius: 4
    color: "#ffffff"
    border.width: input.activeFocus ? 2 : 1
    border.color: input.activeFocus ? "#0d6efd" : "#dee2e6"

    TextInput {
        id: input
        anchors.fill: parent
        anchors.margins: 8
        verticalAlignment: Text.AlignVCenter
        font.pixelSize: 13
        color: "#212529"
        selectByMouse: true

        // 占位符文本
        Text {
            anchors.fill: parent
            text: placeholderText
            font: input.font
            color: "#adb5bd"
            verticalAlignment: Text.AlignVCenter
            visible: !input.text && !input.activeFocus
        }
    }

    onTextChanged: {
        console.log("文本变化:", text)
    }
}
