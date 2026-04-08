import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ModernDialog {
    id: dialog
    title: "确认删除页面"
    width: 450
    height: 220
    standardButtons: Dialog.NoButton

    property string pageName: ""
    property bool isDefaultPage: false
    signal deleteConfirmed()

    onOpened: {
        if (isDefaultPage) {
            errorMessage.text = "默认页面不可删除！"
            errorMessage.visible = true
        } else {
            errorMessage.visible = false
        }
    }

    contentItem: Column {
        spacing: 20
        width: parent.width - 40

        Row {
            width: parent.width
            spacing: 15

            Rectangle {
                width: 50
                height: 50
                radius: 25
                color: isDefaultPage ? "#6c757d" : "#dc3545"

                Text {
                    anchors.centerIn: parent
                    text: "!"
                    font.pixelSize: 24
                    font.bold: true
                    color: "#ffffff"
                }
            }

            Column {
                width: parent.width - 75
                spacing: 5

                Text {
                    text: isDefaultPage ? "不能删除默认页面" : "确定要删除当前页面吗？"
                    font.pixelSize: 16
                    font.bold: true
                    color: "#212529"
                    wrapMode: Text.Wrap
                    width: parent.width
                }

                Text {
                    text: isDefaultPage ?
                        "默认页面是系统必需页面，用于存储基础数据。" :
                        "此操作不可撤销，页面内的所有数据都将被永久删除。"
                    font.pixelSize: 14
                    color: isDefaultPage ? "#6c757d" : "#dc3545"
                    wrapMode: Text.Wrap
                    width: parent.width
                }

                Text {
                    text: pageName ? "页面名称: " + pageName : ""
                    font.pixelSize: 14
                    color: "#6c757d"
                    font.bold: true
                    width: parent.width
                }
            }
        }

        // 错误消息
        Text {
            id: errorMessage
            width: parent.width
            visible: false
            text: ""
            color: "#dc3545"
            font.pixelSize: 13
            wrapMode: Text.Wrap
        }

        // 按钮区域
        Row {
            width: parent.width
            spacing: 20

            Item { width: parent.width - 180; height: 1 }

            ModernButton {
                text: "关闭"
                width: 100
                height: 40
                backgroundColor: "#6c757d"
                hoverColor: "#5a6268"
                textColor: "#ffffff"
                onClicked: dialog.reject()
                visible: isDefaultPage
            }

            ModernButton {
                text: "取消"
                width: 100
                height: 40
                backgroundColor: "#6c757d"
                hoverColor: "#5a6268"
                textColor: "#ffffff"
                onClicked: dialog.reject()
                visible: !isDefaultPage
            }

            ModernButton {
                text: "删除"
                width: 100
                height: 40
                backgroundColor: "#dc3545"
                hoverColor: "#bb2d3b"
                textColor: "#ffffff"
                onClicked: {
                    dialog.deleteConfirmed()
                    dialog.accept()
                }
                enabled: !isDefaultPage
                visible: !isDefaultPage
            }
        }
    }
}
