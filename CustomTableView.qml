import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: customTableView

    // === 核心功能属性 ===
    property var dataModel
    property var selectedRows: []
    property int currentRow: -1
    property bool multiSelection: false

    property color tableBackgroundColor: "#ffffff"
    property color tableSurfaceColor: "#f8f9fa"
    property color tableCardColor: "#ffffff"
    property color tableTextPrimary: "#212529"
    property color tableTextSecondary: "#6c757d"
    property color tableAccentColor: "#0d6efd"
    property color tableBorderColor: "#dee2e6"
    property color tableSelectionColor: Qt.rgba(13/255, 110/255, 253/255, 0.15)

    property color rowHoverColor: "#f0f7ff"
    property color rowSelectedColor: "#e3f2fd"
    property color cellSelectedColor: "#d1e9ff"
    property int selectionCount: selectedRows.length

    // === 内部使用的别名 ===
    property color headerColor: tableCardColor
    property color rowColor: tableSurfaceColor
    property color alternateRowColor: tableCardColor
    property color lineColor: tableBorderColor

    // === 信号 ===
    signal selectionChanged()

    color: tableBackgroundColor
    clip: true

    // 列宽数组
    property var columnWidths: []

    // 计算列宽 - 确保完全适配表格宽度
    function calculateColumnWidths() {
        if (!dataModel || dataModel.columnCount <= 0) {
            columnWidths = []
            return []
        }

        var colCount = dataModel.columnCount
        var availableWidth = width  // 使用完整宽度

        console.log("计算列宽 - 可用宽度:", availableWidth, "列数:", colCount)

        if (availableWidth <= 0) {
            // 如果宽度未知，返回默认值
            var defaultWidths = []
            for (var i = 0; i < colCount; i++) {
                defaultWidths.push(150)
            }
            columnWidths = defaultWidths
            return defaultWidths
        }

        var widths = []
        var baseWidth = Math.floor(availableWidth / colCount)

        console.log("基础列宽:", baseWidth)

        // 确保每列有合理的宽度
        var minWidth = 100
        var maxWidth = 300

        // 调整宽度
        if (baseWidth < minWidth) {
            baseWidth = minWidth
        } else if (baseWidth > maxWidth) {
            baseWidth = maxWidth
        }

        // 分配宽度
        var totalWidth = 0
        for (var i = 0; i < colCount; i++) {
            widths.push(baseWidth)
            totalWidth += baseWidth
        }

        // 调整最后一列以填满宽度
        if (totalWidth < availableWidth) {
            var remainingWidth = availableWidth - totalWidth
            widths[widths.length - 1] += remainingWidth
        }

        console.log("最终列宽:", widths, "总宽度:", totalWidth)
        columnWidths = widths
        return widths
    }

    // 强制重新计算布局
    function forceLayoutUpdate() {
        if (dataModel && dataModel.columnCount > 0) {
            calculateColumnWidths()
            if (listView) {
                listView.forceLayout()
            }
            if (headerRowLayout) {
                headerRowLayout.forceLayout()
            }
        }
    }

    // 响应宽度变化
    onWidthChanged: {
        console.log("表格宽度变化为:", width)
        if (width > 0) {
            Qt.callLater(forceLayoutUpdate)
        }
    }

    onDataModelChanged: {
        console.log("数据模型变化，清空选择")
        clearSelection()
    }

    Connections {
        target: dataModel
        function onRowCountChanged() {
            console.log("数据行数变化，当前行数:", dataModel.rowCount, "当前选中:", selectedRows)
            // 清理超出范围的选中索引
            var validSelections = []
            for (var i = 0; i < selectedRows.length; i++) {
                if (selectedRows[i] < dataModel.rowCount) {
                    validSelections.push(selectedRows[i])
                }
            }

            if (validSelections.length !== selectedRows.length) {
                console.log("清理无效选择，从", selectedRows.length, "到", validSelections.length)
                selectedRows = validSelections
                selectionCount = selectedRows.length
                if (selectedRows.length > 0) {
                    currentRow = selectedRows[selectedRows.length - 1]
                } else {
                    currentRow = -1
                }
                selectionChanged()
            }
        }
    }

    // 主表格布局
    Column {
        anchors.fill: parent
        spacing: 0

        // 表头 - 固定在顶部
        Rectangle {
            id: headerRow
            width: parent.width
            height: 48
            color: headerColor
            z: 2

            Row {
                id: headerRowLayout
                anchors.fill: parent
                spacing: 0

                Repeater {
                    model: dataModel ? dataModel.columnCount : 0

                    Rectangle {
                        id: headerCell
                        width: columnWidths.length > index ? columnWidths[index] : 150
                        height: 48

                        color: headerColor

                        // 表头文本
                        Text {
                            anchors.fill: parent
                            anchors.leftMargin: 12
                            anchors.rightMargin: 12
                            anchors.verticalCenter: parent.verticalCenter
                            text: {
                                if (dataModel) {
                                    // 使用 headerData 方法获取表头文本
                                    var headerText = dataModel.headerData(index, Qt.Horizontal)
                                    console.log("表头", index, ":", headerText)
                                    return headerText
                                }
                                return ""
                            }
                            font.pixelSize: 13
                            font.bold: true
                            color: tableTextPrimary
                            elide: Text.ElideRight
                        }

                        // 列分隔线
                        Rectangle {
                            anchors.right: parent.right
                            anchors.verticalCenter: parent.verticalCenter
                            width: 1
                            height: 24
                            color: "#e0e0e0"
                            visible: index < (dataModel ? dataModel.columnCount - 1 : 0)
                        }
                    }
                }
            }

            // 表头底部边框
            Rectangle {
                anchors.bottom: parent.bottom
                width: parent.width
                height: 2
                color: "#0d6efd"
            }
        }

        // 表格内容区域 - 使用 Flickable 实现滚动
        Flickable {
            id: tableFlickable
            width: parent.width
            height: parent.height - headerRow.height
            contentWidth: parent.width
            contentHeight: listView.height
            boundsBehavior: Flickable.StopAtBounds
            clip: true

            // 数据列表
            ListView {
                id: listView
                width: parent.width
                height: contentHeight
                model: dataModel
                interactive: false  // 让 Flickable 处理滚动

                delegate: Rectangle {
                    id: rowDelegate
                    width: listView.width
                    height: 48

                    property int rowIndex: index
                    property bool isSelected: {
                        var selected = customTableView.selectedRows.indexOf(index) !== -1
                        return selected
                    }
                    property bool isCurrent: customTableView.currentRow === index

                    // 行背景色
                    color: {
                        if (isSelected) {
                            return rowSelectedColor
                        }
                        return index % 2 === 0 ? rowColor : alternateRowColor
                    }

                    Row {
                        anchors.fill: parent
                        spacing: 0

                        Repeater {
                            model: dataModel ? dataModel.columnCount : 0

                            delegate: Rectangle {
                                id: dataCell
                                width: columnWidths.length > index ? columnWidths[index] : 150
                                height: 48

                                property bool isSelected: rowDelegate.isSelected
                                property int cellColumnIndex: index  // 修复：正确存储列索引

                                // 单元格背景
                                color: isSelected ? cellSelectedColor : "transparent"

                                // 单元格内容 - 关键修复：使用正确的列索引
                                Text {
                                    anchors.fill: parent
                                    anchors.leftMargin: 12
                                    anchors.rightMargin: 12
                                    anchors.verticalCenter: parent.verticalCenter

                                    // 关键修复：使用 dataModel.data() 的正确方式
                                    text: {
                                        if (dataModel && rowIndex >= 0 && cellColumnIndex >= 0) {
                                            var modelIndex = dataModel.index(rowIndex, cellColumnIndex)
                                            if (modelIndex.valid) {
                                                var value = dataModel.data(modelIndex, Qt.DisplayRole)
                                                return value ? value.toString() : ""
                                            }
                                        }
                                        return ""
                                    }

                                    font.pixelSize: 13
                                    color: tableTextPrimary
                                    elide: Text.ElideRight
                                }

                                // 列分隔线
                                Rectangle {
                                    anchors.right: parent.right
                                    anchors.verticalCenter: parent.verticalCenter
                                    width: 1
                                    height: 24
                                    color: "#f0f0f0"
                                    visible: index < (dataModel ? dataModel.columnCount - 1 : 0)
                                }
                            }
                        }
                    }

                    // 行分隔线
                    Rectangle {
                        anchors.bottom: parent.bottom
                        width: parent.width
                        height: 1
                        color: "#f0f0f0"
                    }

                    // 鼠标交互区域
                    MouseArea {
                        anchors.fill: parent
                        hoverEnabled: true
                        acceptedButtons: Qt.LeftButton

                        onEntered: {
                            if (!rowDelegate.isSelected) {
                                rowDelegate.color = rowHoverColor
                            }
                        }

                        onExited: {
                            if (!rowDelegate.isSelected) {
                                rowDelegate.color = index % 2 === 0 ? rowColor : alternateRowColor
                            }
                        }

                        onClicked: function(mouse) {
                            var clickedRowIndex = rowIndex

                            if (customTableView.multiSelection && (mouse.modifiers & Qt.ControlModifier)) {
                                customTableView.toggleRowSelection(clickedRowIndex)
                            } else if (customTableView.multiSelection && (mouse.modifiers & Qt.ShiftModifier)) {
                                customTableView.selectRowRange(clickedRowIndex)
                            } else {
                                customTableView.selectSingleRow(clickedRowIndex)
                            }
                        }
                    }
                }

                // 空状态提示
                Text {
                    anchors.centerIn: parent
                    text: "暂无数据"
                    font.pixelSize: 14
                    color: tableTextSecondary
                    visible: !dataModel || dataModel.rowCount === 0
                }
            }
        }
    }

    function selectSingleRow(row) {
        console.log("选择单行:", row, "，当前选中的行:", selectedRows)
        console.log("数据模型行数:", dataModel ? dataModel.rowCount : 0)

        // 验证行索引是否有效
        if (row < 0 || row >= (dataModel ? dataModel.rowCount : 0)) {
            console.error("无效的行索引:", row)
            return
        }

        selectedRows = [row]
        currentRow = row
        selectionCount = selectedRows.length
        console.log("选择完成，当前选中:", selectedRows, "选择计数:", selectionCount)
        selectionChanged()

        // 强制刷新表格显示
        if (listView && listView.contentItem) {
            listView.forceLayout()
        }
    }

    function toggleRowSelection(row) {
        console.log("切换行选择:", row, "，当前选中的行:", selectedRows)

        // 验证行索引是否有效
        if (row < 0 || row >= (dataModel ? dataModel.rowCount : 0)) {
            console.error("无效的行索引:", row)
            return
        }

        var index = selectedRows.indexOf(row)
        if (index !== -1) {
            selectedRows.splice(index, 1)
            console.log("取消选择行:", row)
        } else {
            selectedRows.push(row)
            console.log("选择行:", row)
        }

        if (selectedRows.length > 0) {
            currentRow = selectedRows[selectedRows.length - 1]
        } else {
            currentRow = -1
        }

        selectionCount = selectedRows.length
        console.log("切换完成，当前选中:", selectedRows, "选择计数:", selectionCount)
        selectionChanged()

        // 强制刷新表格显示
        if (listView && listView.contentItem) {
            listView.forceLayout()
        }
    }

    function selectRowRange(toRow) {
        console.log("选择行范围，到行:", toRow, "当前行:", currentRow)

        if (currentRow < 0 || selectedRows.length === 0) {
            selectSingleRow(toRow)
            return
        }

        var fromRow = currentRow
        var startRow = Math.min(fromRow, toRow)
        var endRow = Math.max(fromRow, toRow)

        selectedRows = []
        for (var i = startRow; i <= endRow; i++) {
            // 检查行索引是否有效
            if (i >= 0 && i < (dataModel ? dataModel.rowCount : 0)) {
                selectedRows.push(i)
            }
        }

        currentRow = toRow
        selectionCount = selectedRows.length
        console.log("范围选择完成，选中行:", selectedRows, "选择计数:", selectionCount)
        selectionChanged()

        // 强制刷新表格显示
        if (listView && listView.contentItem) {
            listView.forceLayout()
        }
    }

    // 添加一个函数来清除选择
    function clearSelection() {
        console.log("clearSelection 调用，当前选中:", selectedRows)
        selectedRows = []
        currentRow = -1
        selectionCount = 0
        selectionChanged()

        // 强制刷新表格显示
        if (listView && listView.contentItem) {
            listView.forceLayout()
        }
    }

    function validateSelections() {
        console.log("验证选择状态")
        if (!dataModel) {
            clearSelection()
            return
        }

        var validSelections = []
        for (var i = 0; i < selectedRows.length; i++) {
            if (selectedRows[i] >= 0 && selectedRows[i] < dataModel.rowCount) {
                validSelections.push(selectedRows[i])
            }
        }

        if (validSelections.length !== selectedRows.length) {
            console.log("修复选择状态，从", selectedRows, "到", validSelections)
            selectedRows = validSelections
            selectionCount = selectedRows.length
            if (selectedRows.length > 0) {
                currentRow = selectedRows[selectedRows.length - 1]
            } else {
                currentRow = -1
            }
            selectionChanged()
        }
    }

    // 组件完成时初始化
    Component.onCompleted: {
        console.log("CustomTableView初始化完成")
        validateSelections()
    }
}
