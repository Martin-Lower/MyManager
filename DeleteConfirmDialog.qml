import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ModernDialog {
    id: dialog
    title: "确认删除"
    width: 450
    height: 220
    standardButtons: Dialog.NoButton

    property int selectedRowCount: 0
    signal deleteConfirmed()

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
                color: "#ffc107"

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
                    text: "确定要删除选中的数据吗？"
                    font.pixelSize: 16
                    font.bold: true
                    color: "#212529"
                    wrapMode: Text.Wrap
                    width: parent.width
                }

                Text {
                    text: "此操作不可撤销，将永久删除 " + selectedRowCount + " 行数据。"
                    font.pixelSize: 14
                    color: "#dc3545"
                    wrapMode: Text.Wrap
                    width: parent.width
                }
            }
        }

        // 按钮区域
        Row {
            width: parent.width
            spacing: 20

            Item { width: parent.width - 180; height: 1 }

            ModernButton {
                text: "取消"
                width: 100
                height: 40
                backgroundColor: "#6c757d"
                hoverColor: "#5a6268"
                textColor: "#ffffff"
                onClicked: dialog.reject()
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
            }
        }
    }
}
