import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ModernDialog {
    id: dialog
    title: "创建新页面"
    width: 650
    height: 750
    minimumWidth: 600
    minimumHeight: 600
    standardButtons: Dialog.NoButton

    property alias pageNameField: pageNameInput
    property alias eventNameField: eventNameInput
    property alias descriptionField: descriptionInput
    property var additionalFields: []

    signal createPageRequested(string pageName, var headers)

    function addAdditionalField() {
        var newArray = additionalFields.slice()
        newArray.push("")
        additionalFields = newArray
    }

    function removeAdditionalField(index) {
        var newArray = additionalFields.slice()
        newArray.splice(index, 1)
        additionalFields = newArray
    }

    function updateAdditionalField(index, value) {
        var newArray = additionalFields.slice()
        newArray[index] = value
        additionalFields = newArray
    }

    contentItem: Column {
        spacing: 15
        width: parent.width - 40

        Text {
            width: parent.width
            text: "创建新的数据页面（带*号为必填项）"
            font.pixelSize: 14
            color: "#6c757d"
            wrapMode: Text.Wrap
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

        ScrollView {
            width: parent.width
            height: 500
            clip: true

            ScrollBar.vertical.policy: ScrollBar.AsNeeded

            Column {
                width: parent.width - 20
                spacing: 15

                // 页面名称
                Column {
                    width: parent.width
                    spacing: 5

                    Text {
                        text: "页面名称 *"
                        font.pixelSize: 14
                        font.bold: true
                        color: "#6c757d"
                    }

                    TextFieldModern {
                        id: pageNameInput
                        width: parent.width
                        placeholderText: "请输入页面名称（将显示在标签页）"
                        height: 40
                    }
                }

                // 事件名称
                Column {
                    width: parent.width
                    spacing: 5

                    Text {
                        text: "事件名称 *"
                        font.pixelSize: 14
                        font.bold: true
                        color: "#6c757d"
                    }

                    TextFieldModern {
                        id: eventNameInput
                        width: parent.width
                        placeholderText: "请输入事件名称（表格第一列标题）"
                        height: 40
                    }
                }

                // 事件描述
                Column {
                    width: parent.width
                    spacing: 5

                    Text {
                        text: "事件描述 *"
                        font.pixelSize: 14
                        font.bold: true
                        color: "#6c757d"
                    }

                    TextFieldModern {
                        id: descriptionInput
                        width: parent.width
                        placeholderText: "请输入事件描述（表格第二列标题）"
                        height: 40
                    }
                }

                // 附加属性区域
                Column {
                    width: parent.width
                    spacing: 10

                    Text {
                        text: "其他属性（可选）"
                        font.pixelSize: 14
                        font.bold: true
                        color: "#6c757d"
                    }

                    Text {
                        text: "每个属性将作为一列显示在表格中"
                        font.pixelSize: 12
                        color: "#6c757d"
                    }

                    // 附加字段列表
                    Column {
                        width: parent.width
                        spacing: 10

                        Repeater {
                            model: dialog.additionalFields

                            delegate: Row {
                                width: parent.width
                                spacing: 10

                                TextFieldModern {
                                    width: parent.width - 80
                                    placeholderText: "属性名称（如：金额、日期等）"
                                    text: modelData
                                    height: 38

                                    onTextChanged: {
                                        dialog.updateAdditionalField(index, text)
                                    }
                                }

                                ModernButton {
                                    text: "删除"
                                    width: 70
                                    backgroundColor: "#dc3545"
                                    hoverColor: "#bb2d3b"
                                    textColor: "#ffffff"
                                    height: 38
                                    onClicked: {
                                        dialog.removeAdditionalField(index)
                                    }
                                }
                            }
                        }
                    }

                    ModernButton {
                        text: "添加属性"
                        width: 120
                        height: 40
                        onClicked: {
                            dialog.addAdditionalField()
                        }
                    }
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
                text: "创建"
                width: 100
                height: 40
                backgroundColor: "#0d6efd"
                hoverColor: "#0b5ed7"
                textColor: "#ffffff"
                onClicked: {
                    // 验证逻辑
                    if (pageNameInput.text.trim() === "") {
                        errorMessage.text = "页面名称不能为空"
                        errorMessage.visible = true
                        return
                    }

                    if (eventNameInput.text.trim() === "") {
                        errorMessage.text = "事件名称不能为空"
                        errorMessage.visible = true
                        return
                    }

                    if (descriptionInput.text.trim() === "") {
                        errorMessage.text = "事件描述不能为空"
                        errorMessage.visible = true
                        return
                    }

                    var headers = [
                        eventNameInput.text.trim(),
                        descriptionInput.text.trim()
                    ]

                    // 添加有效的附加属性
                    for (var i = 0; i < dialog.additionalFields.length; i++) {
                        var field = dialog.additionalFields[i].trim()
                        if (field !== "") {
                            headers.push(field)
                        }
                    }

                    dialog.createPageRequested(pageNameInput.text.trim(), headers)
                    dialog.accept()
                }
            }
        }
    }
}
