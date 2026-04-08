import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ModernDialog {
    id: dialog
    title: "提示"
    width: 400
    height: 200
    standardButtons: Dialog.NoButton

    property string message: ""

    contentItem: Column {
        spacing: 20
        width: parent.width - 40

        Text {
            width: parent.width
            text: dialog.message
            font.pixelSize: 14
            color: "#212529"
            wrapMode: Text.Wrap
        }

        // 按钮区域
        Row {
            width: parent.width
            spacing: 20

            Item { width: parent.width - 100; height: 1 }

            ModernButton {
                text: "确定"
                width: 100
                height: 40
                backgroundColor: "#0d6efd"
                hoverColor: "#0b5ed7"
                textColor: "#ffffff"
                onClicked: dialog.accept()
            }
        }
    }
}
