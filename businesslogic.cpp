#include "BusinessLogic.h"
#include <QDebug>

BusinessLogic::BusinessLogic(QObject *parent)
    : QObject(parent)
{
}

// Getter/Setter 实现
DatabaseManager* BusinessLogic::databaseManager() const
{
    return m_databaseManager;
}

void BusinessLogic::setDatabaseManager(DatabaseManager* manager)
{
    if (m_databaseManager != manager) {
        m_databaseManager = manager;
        emit databaseManagerChanged();
    }
}

PageManager* BusinessLogic::pageManager() const
{
    return m_pageManager;
}

void BusinessLogic::setPageManager(PageManager* manager)
{
    if (m_pageManager != manager) {
        m_pageManager = manager;
        emit pageManagerChanged();
    }
}

DataModel* BusinessLogic::currentDataModel() const
{
    return m_currentDataModel;
}

void BusinessLogic::setCurrentDataModel(DataModel* model)
{
    if (m_currentDataModel != model) {
        m_currentDataModel = model;
        // 可以在这里加一行日志，确保模型确实切换了
        qDebug() << "DataModel switched.";
        emit currentDataModelChanged();
    }
}

// 业务方法实现
bool BusinessLogic::addData(const QVariantList &data)
{
    qDebug() << "BusinessLogic::addData called";
    qDebug() << "当前页面索引:" << m_currentPageIndex;
    qDebug() << "添加的数据:" << data;

    if (!m_databaseManager) {
        qDebug() << "数据库管理器为空";
        emit operationCompleted(false, "数据库未连接");
        return false;
    }

    if (!m_databaseManager->isOpen()) {
        qDebug() << "数据库未打开";
        emit operationCompleted(false, "数据库未连接");
        return false;
    }

    if (m_currentPageIndex < 0) {
        qDebug() << "未选择页面";
        emit operationCompleted(false, "未选择页面");
        return false;
    }

    // 验证数据格式
    if (data.isEmpty()) {
        qDebug() << "数据为空";
        emit operationCompleted(false, "数据为空");
        return false;
    }

    qDebug() << "调用databaseManager->addData";
    bool success = m_databaseManager->addData(m_currentPageIndex, data);
    qDebug() << "添加数据结果:" << success;

    if (success) {
        refreshCurrentPage();
        emit operationCompleted(true, "数据添加成功");
    } else {
        emit operationCompleted(false, "数据添加失败");
    }

    return success;
}

bool BusinessLogic::deleteData(const QString &eventName)
{
    if (!m_databaseManager || !m_databaseManager->isOpen()) {
        emit operationCompleted(false, "数据库未连接");
        return false;
    }

    if (m_currentPageIndex < 0) {
        emit operationCompleted(false, "未选择页面");
        return false;
    }

    // 1. 先操作数据库
    bool success = m_databaseManager->deleteData(m_currentPageIndex, eventName);

    if (success) {
        // 2. 数据库删除成功后，直接操作内存模型，而不是重新加载
        if (m_currentDataModel) {
            // 假设第一列是 EventName (根据你之前的逻辑推断)
            // 如果你的 EventName 不是第0列，请修改这里的 0
            int targetColumn = 0;

            QList<int> rowsToDelete;
            int rowCount = m_currentDataModel->rowCount();

            // 倒序查找，找到匹配 eventName 的行
            for (int i = 0; i < rowCount; ++i) {
                // 获取第 i 行，第 targetColumn 列的数据
                QString val = m_currentDataModel->getData(i, targetColumn).toString();
                if (val == eventName) {
                    rowsToDelete.append(i);
                }
            }

            // 调用 DataModel 现有的 removeRows 方法，它内部会正确处理 beginRemoveRows/endRemoveRows
            if (!rowsToDelete.isEmpty()) {
                m_currentDataModel->removeRows(rowsToDelete);
            }
        }

        // 【关键】不要再调用 loadPageData 或 refreshCurrentPage 了！
        // loadPageData(m_currentPageIndex); <--- 这行代码是导致无法选中的罪魁祸首

        emit operationCompleted(true, "数据删除成功");
    } else {
        emit operationCompleted(false, "数据删除失败");
    }

    return success;
}

bool BusinessLogic::deleteMultipleData(const QStringList &eventNames)
{
    qDebug() << "BusinessLogic::deleteMultipleData called";

    if (!m_databaseManager || !m_databaseManager->isOpen()) {
        emit operationCompleted(false, "数据库未连接");
        return false;
    }

    if (eventNames.isEmpty()) {
        emit operationCompleted(false, "没有选择要删除的数据");
        return false;
    }

    // 1. 操作数据库
    bool success = m_databaseManager->deleteMultipleData(m_currentPageIndex, eventNames);

    if (success) {
        // 2. 同步更新 UI 模型
        if (m_currentDataModel) {
            int targetColumn = 0; // 假设 eventName 在第0列
            QList<int> rowsToDelete;

            // 为了提高查找效率，将要删除的名字放入 Set
            QSet<QString> namesToDelete(eventNames.begin(), eventNames.end());
            int rowCount = m_currentDataModel->rowCount();

            for (int i = 0; i < rowCount; ++i) {
                QString val = m_currentDataModel->getData(i, targetColumn).toString();
                if (namesToDelete.contains(val)) {
                    rowsToDelete.append(i);
                }
            }

            if (!rowsToDelete.isEmpty()) {
                m_currentDataModel->removeRows(rowsToDelete);
            }
        }

        // 【关键】同样去掉了 refreshCurrentPage()
        emit operationCompleted(true, "成功删除 " + QString::number(eventNames.size()) + " 行数据");
    } else {
        emit operationCompleted(false, "数据删除失败");
    }

    return success;
}


bool BusinessLogic::createPage(const QString &pageName, const QVariantList &headers)
{
    qDebug() << "BusinessLogic::createPage called";
    qDebug() << "页面名称:" << pageName;
    qDebug() << "传入的UI表头:" << headers;

    if (!m_databaseManager || !m_databaseManager->isOpen()) {
        emit operationCompleted(false, "数据库未连接");
        return false;
    }

    // 构建表定义：page_name + headers
    QVariantList tableDefinition;
    tableDefinition.append(pageName); // 第一个是page_name

    // 添加其他所有表头
    for (const QVariant &header : headers) {
        tableDefinition.append(header);
    }

    qDebug() << "完整表定义(page_name + UI表头):" << tableDefinition;

    bool success = m_databaseManager->createNewTable(tableDefinition);
    qDebug() << "创建表结果:" << success;

    if (success) {
        // 获取新创建的页面索引
        int newIndex = m_databaseManager->getTableCount() - 1;
        qDebug() << "新页面索引:" << newIndex;

        // 立即从数据库获取表头并添加到PageManager
        if (m_pageManager) {
            QStringList headerList;
            for (const QVariant &header : headers) {
                headerList.append(header.toString());
            }
            qDebug() << "PageManager存储的表头:" << headerList;
            m_pageManager->addPage(pageName, headerList);
        }

        // 切换到新页面并加载数据
        loadPageData(newIndex);

        emit operationCompleted(true, "页面创建成功");

        // 特别发出信号通知页面更新
        emit pageDataLoaded(newIndex);
    } else {
        emit operationCompleted(false, "页面创建失败");
    }

    return success;
}

bool BusinessLogic::deleteCurrentPage()
{
    if (!m_databaseManager || !m_databaseManager->isOpen()) {
        emit operationCompleted(false, "数据库未连接");
        return false;
    }

    if (m_currentPageIndex < 0) {
        emit operationCompleted(false, "未选择页面");
        return false;
    }

    // 禁止删除第一个页面（默认页面）
    if (m_currentPageIndex == 0) {
        emit operationCompleted(false, "默认页面不可删除");
        return false;
    }

    bool success = m_databaseManager->deleteTable(m_currentPageIndex);
    if (success) {
        // 从页面管理器中移除
        if (m_pageManager) {
            m_pageManager->removePage(m_currentPageIndex);
        }

        // 更新当前页面索引（回到第一个页面）
        m_currentPageIndex = 0;

        // 加载第一个页面的数据
        loadPageData(0);

        emit operationCompleted(true, "页面删除成功");
    } else {
        emit operationCompleted(false, "页面删除失败");
    }

    return success;
}

void BusinessLogic::loadPageData(int pageIndex)
{
    qDebug() << "BusinessLogic::loadPageData, 页面索引:" << pageIndex;

    if (!m_databaseManager || !m_databaseManager->isOpen()) {
        qDebug() << "数据库未连接";
        return;
    }

    m_currentPageIndex = pageIndex;

    // 获取表头和数据
    QVariantList headers = m_databaseManager->getTableHeaders(pageIndex);
    QVariantList data = m_databaseManager->getTableData(pageIndex);

    qDebug() << "获取到的表头数量:" << headers.size();
    qDebug() << "获取到的数据行数:" << data.size();

    if (data.size() > 0) {
        qDebug() << "第一行数据类型:" << data[0].typeName();
    }

    if (m_currentDataModel) {
        qDebug() << "更新数据模型";
        m_currentDataModel->setTableData(headers, data);
    }

    emit pageDataLoaded(pageIndex);
}

void BusinessLogic::refreshCurrentPage()
{
    if (m_currentPageIndex >= 0) {
        loadPageData(m_currentPageIndex);
    }
}
