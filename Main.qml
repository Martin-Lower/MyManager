import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: appWindow
    visible: true
    width: 1200
    height: 800
    title: "数据管理器"
    minimumWidth: 1000
    minimumHeight: 700

    // 主题颜色
    readonly property color backgroundColor: "#f8f9fa"
    readonly property color surfaceColor: "#ffffff"
    readonly property color textPrimary: "#212529"
    readonly property color textSecondary: "#6c757d"
    readonly property color accentColor: "#0d6efd"
    readonly property color borderColor: "#dee2e6"
    readonly property color dangerColor: "#dc3545"

    // 状态变量
    property bool isDatabaseOpen: databaseManager ? databaseManager.isOpen : false
    property int currentPageIndex: -1
    property int selectedRowCount: tableView ? tableView.selectionCount : 0
    property bool hasPages: pageManager ? pageManager.pageCount > 0 : false

    // 对话框引用
    property var addItemDialog: null
    property var createPageDialog: null
    property var deleteConfirmDialog: null
    property var deletePageConfirmDialog: null

    // 对话框创建函数
    function createAddItemDialog() {
        if (!addItemDialog) {
            addItemDialog = Qt.createComponent("AddItemDialog.qml").createObject(appWindow)
            addItemDialog.addDataRequested.connect(function(data) {
                if (businessLogic) {
                    businessLogic.addData(data)
                }
            })
        }
        return addItemDialog
    }

    function createCreatePageDialog() {
        if (!createPageDialog) {
            createPageDialog = Qt.createComponent("CreatePageDialog.qml").createObject(appWindow)
            createPageDialog.createPageRequested.connect(function(pageName, headers) {
                if (businessLogic) {
                    businessLogic.createPage(pageName, headers)
                }
            })
        }
        return createPageDialog
    }

    function createDeleteConfirmDialog() {
            if (!deleteConfirmDialog) {
                deleteConfirmDialog = Qt.createComponent("DeleteConfirmDialog.qml").createObject(appWindow)
                deleteConfirmDialog.deleteConfirmed.connect(function() {
                    if (businessLogic && tableView.selectedRows.length > 0) {
                        var eventNames = []
                        console.log("开始删除，选中的行索引:", tableView.selectedRows)

                        // 获取选中的事件名称（第一列）
                        for (var i = 0; i < tableView.selectedRows.length; i++) {
                            var rowIndex = tableView.selectedRows[i]
                            console.log("处理第" + i + "个选中行，索引:", rowIndex)

                            // 使用数据模型的 getData 方法获取数据
                            var eventName = dataModelInstance.getData(rowIndex, 0)
                            console.log("行" + rowIndex + "的事件名称:", eventName)

                            if (eventName && eventName.toString().trim() !== "") {
                                eventNames.push(eventName.toString().trim())
                                console.log("添加事件名称到删除列表:", eventName.toString().trim())
                            } else {
                                console.log("警告：行" + rowIndex + "的事件名称为空或无效")
                            }
                        }

                        console.log("要删除的事件名称列表:", eventNames)

                        if (eventNames.length > 0) {
                            // 执行删除
                            var success = businessLogic.deleteMultipleData(eventNames)

                            if (success) {
                                // 删除成功，清除选择状态
                                console.log("删除成功，清除选择状态")
                                tableView.clearSelection()
                            }
                        } else {
                            console.log("没有有效的事件名称可删除")
                            showMessageDialog("删除失败", "没有找到有效的事件名称")
                        }
                    }
                })
            }
            return deleteConfirmDialog
        }

    function createDeletePageConfirmDialog() {
        if (!deletePageConfirmDialog) {
            deletePageConfirmDialog = Qt.createComponent("DeletePageConfirmDialog.qml").createObject(appWindow)
            deletePageConfirmDialog.deleteConfirmed.connect(function() {
                if (businessLogic && currentPageIndex > 0) {
                    businessLogic.deleteCurrentPage()
                }
            })
        }
        return deletePageConfirmDialog
    }

    // 对话框显示函数
    function showAddItemDialog() {
        if (currentPageIndex < 0) {
            console.log("没有选中页面")
            return
        }

        var dialog = createAddItemDialog()
        if (dialog) {
            // 获取当前页面的表头
            var headers = []
            if (pageManager) {
                headers = pageManager.getPageHeaders(currentPageIndex)
            } else if (databaseManager) {
                headers = databaseManager.getTableHeaders(currentPageIndex)
            }

            dialog.fieldNames = headers
            dialog.open()
        }
    }

    function showCreatePageDialog() {
        var dialog = createCreatePageDialog()
        if (dialog) {
            dialog.open()
        }
    }

    function showDeleteConfirmDialog() {
            if (selectedRowCount <= 0) {
                console.log("没有选中任何行")
                return
            }

            console.log("显示删除对话框，选中行数:", selectedRowCount)

            var dialog = createDeleteConfirmDialog()
            if (dialog) {
                dialog.selectedRowCount = selectedRowCount
                dialog.open()
            }
        }

    function showDeletePageConfirmDialog() {
        if (currentPageIndex < 0) return

        var dialog = createDeletePageConfirmDialog()
        if (dialog) {
            dialog.pageName = pageManager.getPageName(currentPageIndex)
            dialog.isDefaultPage = (currentPageIndex === 0)  // 第一个页面是默认页面
            dialog.open()
        }
    }

    // 初始化数据库和页面
    function initializeApplication() {
        console.log("开始初始化应用程序...")

        if (databaseManager) {
            // 绑定数据库状态
            isDatabaseOpen = Qt.binding(function() {
                return databaseManager.isOpen
            })

            // 监听数据库状态变化
            databaseManager.databaseStatusChanged.connect(function(isOpen) {
                console.log("数据库状态变化:", isOpen)
                if (isOpen) {
                    loadPageTabs()
                }
            })

            // 初始化数据库
            databaseManager.initializeDatabase()
        }
    }

    function loadPageTabs() {
        console.log("加载页面标签...")

        if (!databaseManager || !databaseManager.isOpen) {
            console.log("数据库未打开")
            return
        }

        var tableCount = databaseManager.getTableCount()
        console.log("数据库表数量:", tableCount)

        if (tableCount > 0) {
            // 清空pageManager
            if (pageManager && pageManager.pageCount > 0) {
                while (pageManager.pageCount > 0) {
                    pageManager.removePage(0)
                }
            }

            // 从数据库加载所有页面
            for (var i = 0; i < tableCount; i++) {
                var firstRowData = databaseManager.getFirstRowData(i)
                var headers = databaseManager.getTableHeaders(i)

                if (firstRowData && firstRowData.length > 0) {
                    var pageName = firstRowData[0].toString()
                    var headerList = []

                    for (var j = 0; j < headers.length; j++) {
                        headerList.push(headers[j].toString())
                    }

                    console.log("添加页面:", i, pageName, headerList)
                    pageManager.addPage(pageName, headerList)
                }
            }

            // 加载第一个页面
            if (pageManager.pageCount > 0) {
                currentPageIndex = 0
                businessLogic.loadPageData(0)
            }
        }
    }

    property var messageDialog: null

        function showMessageDialog(title, message) {
            if (!messageDialog) {
                messageDialog = Qt.createComponent("MessageDialog.qml").createObject(appWindow)
            }
            messageDialog.title = title
            messageDialog.message = message
            messageDialog.open()
        }


    // 主窗口背景
    Rectangle {
        anchors.fill: parent
        color: backgroundColor
    }

    // 主布局
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        // 顶部应用栏
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 64
            color: surfaceColor
            radius: 8
            border.width: 1
            border.color: borderColor

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 20
                anchors.rightMargin: 20
                spacing: 16

                // 应用标题
                Text {
                    text: "数据管理器"
                    font.pixelSize: 22
                    font.bold: true
                    color: textPrimary
                }

                // 分隔线
                Rectangle {
                    Layout.fillHeight: true
                    Layout.preferredWidth: 1
                    color: borderColor
                }

                // 页面信息
                Text {
                    text: currentPageIndex >= 0 && pageManager ?
                              "当前页面: " + pageManager.getPageName(currentPageIndex) : "无页面"
                    font.pixelSize: 14
                    color: textSecondary
                }

                // 数据统计
                Text {
                    text: "数据行数: " + (dataModelInstance ? dataModelInstance.rowCount : 0)
                    font.pixelSize: 14
                    color: textSecondary
                }

                Item { Layout.fillWidth: true }

                Row {
                    spacing: 8

                    // 添加数据按钮
                    ModernButton {
                        text: "添加数据"
                        backgroundColor: accentColor
                        hoverColor: "#0b5ed7"
                        textColor: "#ffffff"
                        onClicked: showAddItemDialog()
                        enabled: isDatabaseOpen && hasPages && currentPageIndex >= 0
                    }

                    // 创建页面按钮
                    ModernButton {
                        text: "新建页面"
                        backgroundColor: accentColor
                        hoverColor: "#0b5ed7"
                        textColor: "#ffffff"
                        onClicked: showCreatePageDialog()
                        enabled: isDatabaseOpen
                    }

                    // 删除数据按钮
                    ModernButton {
                        text: "删除数据"
                        backgroundColor: dangerColor
                        hoverColor: "#bb2d3b"
                        textColor: "#ffffff"
                        onClicked: showDeleteConfirmDialog()
                        enabled: selectedRowCount > 0
                    }

                    // 删除页面按钮
                    ModernButton {
                        text: "删除页面"
                        backgroundColor: dangerColor
                        hoverColor: "#bb2d3b"
                        textColor: "#ffffff"
                        onClicked: showDeletePageConfirmDialog()
                        enabled: isDatabaseOpen && hasPages && currentPageIndex >= 0 && currentPageIndex > 0
                    }
                }
            }
        }

        // 页面标签栏
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 48
            color: surfaceColor
            radius: 8
            border.width: 1
            border.color: borderColor

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 12
                anchors.rightMargin: 12
                spacing: 0

                Repeater {
                    model: pageManager ? pageManager.pageNames : []

                    TabButtonModern {
                        text: modelData
                        isSelected: index === currentPageIndex
                        onClicked: {
                            console.log("切换到页面:", index, modelData)
                            currentPageIndex = index
                            // 清空表格选择
                            tableView.selectedRows = []
                            tableView.currentRow = -1
                            selectedRowCount = 0
                            // 加载新页面数据
                            businessLogic.loadPageData(index)
                        }
                    }
                }

                Item { Layout.fillWidth: true }
            }

            // 空页面提示
            Text {
                anchors.centerIn: parent
                text: "暂无页面，点击'新建页面'创建"
                font.pixelSize: 14
                color: textSecondary
                visible: pageManager && pageManager.pageCount === 0
            }
        }

        // 表格区域
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: surfaceColor
            radius: 8
            border.width: 1
            border.color: borderColor
            clip: true

            CustomTableView {
                id: tableView
                anchors.fill: parent
                anchors.margins: 2
                dataModel: dataModelInstance
                multiSelection: true
                visible: hasPages

                // 主题颜色
                tableBackgroundColor: "transparent"
                tableSurfaceColor: "#f8f9fa"
                tableCardColor: "#ffffff"
                tableTextPrimary: textPrimary
                tableTextSecondary: textSecondary
                tableAccentColor: accentColor
                tableBorderColor: "#e0e0e0"
                tableSelectionColor: Qt.rgba(13/255, 110/255, 253/255, 0.15)
                rowHoverColor: "#f0f7ff"
                rowSelectedColor: "#e3f2fd"
                cellSelectedColor: "#d1e9ff"

                // 监听选择变化
                onDataModelChanged: {
                    console.log("数据模型变化，强制更新布局")
                    Qt.callLater(function() {
                        tableView.forceLayoutUpdate()
                    })
                }
                Connections {
                    target: businessLogic
                    function onPageDataLoaded(pageIndex) {
                        console.log("页面数据加载完成，更新表格，页面:", pageIndex)
                        // 确保列宽重新计算
                        Qt.callLater(function() {
                            tableView.forceLayoutUpdate()
                            // 清空选择
                            tableView.selectedRows = []
                            tableView.currentRow = -1
                        })
                    }
                }

            }

            // 空数据提示
            Text {
                anchors.centerIn: parent
                text: "暂无数据，点击'添加数据'按钮添加"
                font.pixelSize: 14
                color: textSecondary
                visible: hasPages && (!dataModelInstance || dataModelInstance.rowCount === 0)
            }

            // 无页面提示
            Text {
                anchors.centerIn: parent
                text: "没有页面，点击'新建页面'创建第一个页面"
                font.pixelSize: 14
                color: textSecondary
                visible: !hasPages
            }
        }

        // 底部状态栏
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 32
            color: surfaceColor
            radius: 8
            border.width: 1
            border.color: selectedRowCount > 0 ? "#198754" : borderColor

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 16
                anchors.rightMargin: 16

                Text {
                    text: {
                        if (!hasPages) return "无页面"
                        if (selectedRowCount > 0) return "已选择 " + selectedRowCount + " 行"
                        return "就绪"
                    }
                    font.pixelSize: 12
                    color: {
                        if (!hasPages) return textSecondary
                        if (selectedRowCount > 0) return "#198754"
                        return textSecondary
                    }
                    font.bold: selectedRowCount > 0
                }

                Item { Layout.fillWidth: true }

                // 页面信息
                Text {
                    text: hasPages ? ("页面 " + (currentPageIndex + 1) + "/" + pageManager.pageCount) : "无页面"
                    font.pixelSize: 12
                    color: textSecondary
                }
            }
        }
    }

    // 组件初始化
    Component.onCompleted: {
            console.log("应用程序初始化...")

            // 监听页面加载
            if (businessLogic) {
                businessLogic.pageDataLoaded.connect(function(pageIndex) {
                    console.log("页面数据加载完成:", pageIndex)
                    currentPageIndex = pageIndex
                    // 页面加载后清空选择
                    if (tableView) {
                        tableView.clearSelection()
                    }
                })

                businessLogic.operationCompleted.connect(function(success, message) {
                    console.log("操作结果:", success, message)
                    if (success) {
                        if (message.includes("删除")) {
                            // 删除操作后，确保选择状态正确
                            console.log("删除操作完成，验证选择状态")
                            if (tableView) {
                                tableView.validateSelections()
                            }
                        }

                        if (message.includes("页面创建") || message.includes("页面删除")) {
                            // 重新加载页面标签
                            loadPageTabs()
                        }
                    }
                })
            }

            // 监听页面数量变化
            if (pageManager) {
                pageManager.pageCountChanged.connect(function() {
                    hasPages = pageManager.pageCount > 0
                    console.log("页面数量变化:", pageManager.pageCount)
                })
            }

            // 开始初始化
            initializeApplication()
        }
}
