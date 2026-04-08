import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ModernDialog {
    id: dialog
    title: "添加数据"
    width: 600
    height: 700
    minimumWidth: 550
    minimumHeight: 500
    standardButtons: Dialog.NoButton

    property var fieldNames: []
    property var fieldValues: []
    property var fieldInputs: []

    signal addDataRequested(var data)

    onOpened: {
        console.log("添加数据对话框打开")
        initializeFieldValues()
    }

    onClosed: {
        resetDialog()
    }

    function initializeFieldValues() {
        fieldValues = []
        fieldInputs = []
        for (var i = 0; i < fieldNames.length; i++) {
            fieldValues.push("")
        }
    }

    function resetDialog() {
            // 重置所有输入框
            for (var i = 0; i < fieldInputs.length; i++) {
                if (fieldInputs[i]) {
                    fieldInputs[i].text = ""
                }
            }
            // 清空存储的值
            fieldValues = []
            for (i = 0; i < fieldNames.length; i++) {
                fieldValues.push("")
            }
            errorMessage.visible = false
        }


    contentItem: Column {
        spacing: 15
        width: parent.width - 40

        // 标题
        Text {
            width: parent.width
            text: "填写数据（所有字段均为必填项）"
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

        // 字段列表
        ScrollView {
            width: parent.width
            height: 450
            clip: true

            ScrollBar.vertical.policy: ScrollBar.AsNeeded

            Column {
                width: parent.width - 20
                spacing: 15

                Repeater {
                    model: dialog.fieldNames

                    Column {
                        width: parent.width
                        spacing: 5

                        Text {
                            text: modelData + " *"
                            font.pixelSize: 14
                            font.bold: true
                            color: "#6c757d"
                        }

                        TextFieldModern {
                            id: fieldInput
                            width: parent.width
                            placeholderText: "请输入 " + modelData
                            height: 40

                            Component.onCompleted: {
                                dialog.fieldInputs.push(fieldInput)
                            }

                            onTextChanged: {
                                if (dialog.fieldValues.length <= index) {
                                    dialog.fieldValues.push(text)
                                } else {
                                    dialog.fieldValues[index] = text
                                }
                            }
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
                text: "确定"
                width: 100
                height: 40
                backgroundColor: "#0d6efd"
                hoverColor: "#0b5ed7"
                textColor: "#ffffff"
                onClicked: {
                    // 验证所有字段都已填写
                    var allFilled = true
                    var emptyFields = []

                    for (var i = 0; i < dialog.fieldValues.length; i++) {
                        if (!dialog.fieldValues[i] || dialog.fieldValues[i].trim() === "") {
                            allFilled = false
                            emptyFields.push(dialog.fieldNames[i])
                        }
                    }

                    if (!allFilled) {
                        errorMessage.text = "以下字段必须填写: " + emptyFields.join(", ")
                        errorMessage.visible = true
                        return
                    }

                    dialog.addDataRequested(dialog.fieldValues)
                    dialog.accept()
                }
            }
        }
    }
}
