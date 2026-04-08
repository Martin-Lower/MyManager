import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Dialog {
    id: dialog
    modal: true
    padding: 0

    // 添加最小尺寸支持
    property int minimumWidth: 300
    property int minimumHeight: 200

    // 监听尺寸变化，确保不小于最小尺寸
    onWidthChanged: {
        if (width < minimumWidth) {
            width = minimumWidth
        }
    }

    onHeightChanged: {
        if (height < minimumHeight) {
            height = minimumHeight
        }
    }

    // 移除footer
    footer: null

    background: Rectangle {
        color: backgroundColor
        radius: 8
        border.width: 1
        border.color: borderColor
    }

    // 标题栏
    header: Rectangle {
        height: 50
        color: surfaceColor
        radius: 8
        border.width: 1
        border.color: borderColor

        Text {
            anchors.leftMargin: 20
            text: dialog.title
            font.pixelSize: 16
            font.bold: true
            color: textColor
        }

        // 关闭按钮
        Rectangle {
            id: closeButton
            anchors.right: parent.right
            anchors.rightMargin: 16
            anchors.verticalCenter: parent.verticalCenter
            width: 30
            height: 30
            radius: 4
            color: closeMouseArea.containsMouse ? "#e9ecef" : "transparent"

            Text {
                anchors.centerIn: parent
                text: "×"
                font.pixelSize: 20
                color: textSecondary
            }

            MouseArea {
                id: closeMouseArea
                anchors.fill: parent
                hoverEnabled: true
                onClicked: dialog.reject()
            }
        }
    }
}
