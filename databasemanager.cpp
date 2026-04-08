#include "DatabaseManager.h"
#include <QDebug>
#include <QStandardPaths>
#include <QDir>
#include <QSqlError>
#include <QSqlRecord>
#include <QMessageBox>

DatabaseManager::DatabaseManager(QObject *parent)
    : QObject(parent)
    , m_isInitialized(false)
{
    // 初始化数据库路径
    QString dbDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(dbDir);
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            emit errorOccurred("无法创建数据库目录: " + dbDir);
            return;
        }
    }
    m_dbPath = dbDir + "/mydb.db";

    qDebug() << "数据库路径:" << m_dbPath;
}

DatabaseManager::~DatabaseManager()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
}

bool DatabaseManager::initializeDatabase()
{
    if (m_db.isOpen()) {
        return true;
    }

    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(m_dbPath);

    if (!m_db.open()) {
        QString error = "无法打开数据库: " + m_db.lastError().text();
        qCritical() << error;
        emit errorOccurred(error);
        return false;
    }

    qDebug() << "数据库连接成功";

    // 检查是否需要初始化默认表
    QSqlQuery checkQuery(m_db);
    if (!checkQuery.exec("SELECT name FROM sqlite_master WHERE type='table' AND name='table0'")) {
        emit errorOccurred("检查表时出错: " + checkQuery.lastError().text());
        return false;
    }

    // 如果没有表且是第一次运行，创建默认表
    if (!checkQuery.next()) {
        // 通过AppConfig判断是否是第一次运行
        bool shouldCreateDefaultTable = false;

        // 在QML中我们会通过AppConfig判断，这里先设置true确保能创建
        shouldCreateDefaultTable = true;

        if (shouldCreateDefaultTable) {
            // 创建默认表
            createDefaultTable();
            qDebug() << "首次运行，已创建默认表";
        } else {
            qDebug() << "不是首次运行，跳过默认表创建";
        }
    } else {
        qDebug() << "默认表已存在";
    }

    m_isInitialized = true;
    emit databaseStatusChanged(true);
    return true;
}

bool DatabaseManager::isOpen() const
{
    bool open = m_db.isOpen();
    qDebug() << "DatabaseManager::isOpen() 返回:" << open;
    return open;
}

bool DatabaseManager::openDatabase()
{
    if (m_db.isOpen()) {
        return true;
    }

    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(m_dbPath);

    if (!m_db.open()) {
        QString error = "无法打开数据库: " + m_db.lastError().text();
        emit errorOccurred(error);
        return false;
    }

    return true;
}

void DatabaseManager::createDefaultTable()
{
    QSqlQuery query(m_db);

    // 创建默认表 table0
    QString createTableSQL =
        "CREATE TABLE IF NOT EXISTS table0 ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "page_name TEXT NOT NULL, "
        "event_name TEXT NOT NULL, "
        "description TEXT NOT NULL)";

    if (!query.exec(createTableSQL)) {
        QString error = "创建默认表失败: " + query.lastError().text();
        qCritical() << error;
        emit errorOccurred(error);
        return;
    }

    // 插入默认数据
    QString insertSQL =
        "INSERT INTO table0 (page_name, event_name, description) "
        "VALUES ('默认页面', '事件名称', '事件描述')";

    if (!query.exec(insertSQL)) {
        QString error = "插入默认数据失败: " + query.lastError().text();
        qCritical() << error;
        emit errorOccurred(error);
        return;
    }

    qDebug() << "默认表创建成功";
}

QVariantList DatabaseManager::getTableHeaders(int tableIndex)
{
    qDebug() << "DatabaseManager::getTableHeaders, 表索引:" << tableIndex;

    QVariantList headers;

    if (!openDatabase()) {
        qDebug() << "无法打开数据库";
        return headers;
    }

    QString tableName = getTableNameFromIndex(tableIndex);
    qDebug() << "表名:" << tableName;

    QSqlQuery query(m_db);

    // 获取第一行数据作为表头值（这些值应该显示在UI表头区域）
    QString sql = QString("SELECT * FROM %1 WHERE id = 1 LIMIT 1").arg(tableName);
    qDebug() << "查询SQL:" << sql;

    if (!query.exec(sql)) {
        qDebug() << "查询表头失败:" << query.lastError().text();
        return headers;
    }

    if (query.next()) {
        QSqlRecord record = query.record();
        qDebug() << "记录字段数:" << record.count();

        // 从第一行数据中获取表头值
        // 数据库字段：id(0), page_name(1), event_name(2), description(3), custom_1(4)...
        // UI显示：event_name(2), description(3), custom_1(4)...
        // 跳过id和page_name字段
        for (int i = 2; i < record.count(); ++i) {
            QString fieldValue = query.value(i).toString();
            headers.append(fieldValue);
            qDebug() << "UI表头字段" << i << "->" << fieldValue;
        }
    } else {
        qDebug() << "没有找到第一行数据（表头行）";

        // 尝试从表结构获取字段名作为默认表头
        QSqlQuery pragmaQuery(m_db);
        if (pragmaQuery.exec(QString("PRAGMA table_info(%1)").arg(tableName))) {
            int fieldCount = 0;
            while (pragmaQuery.next()) {
                QString fieldName = pragmaQuery.value("name").toString();
                // 跳过id和page_name
                if (fieldName != "id" && fieldName != "page_name") {
                    if (fieldCount == 0) {
                        headers.append("事件名称");
                    } else if (fieldCount == 1) {
                        headers.append("事件描述");
                    } else {
                        headers.append(QString("属性%1").arg(fieldCount - 1));
                    }
                    fieldCount++;
                }
            }
        }
    }

    qDebug() << "返回UI表头(从event_name开始):" << headers;
    return headers;
}

QVariantList DatabaseManager::getTableData(int tableIndex)
{
    qDebug() << "DatabaseManager::getTableData, 表索引:" << tableIndex;

    QVariantList allData;

    if (!openDatabase()) {
        return allData;
    }

    QString tableName = getTableNameFromIndex(tableIndex);
    QSqlQuery query(m_db);

    // 获取除了第一行（表头行）之外的所有数据
    QString sql = QString("SELECT * FROM %1 WHERE id > 1 ORDER BY id").arg(tableName);
    qDebug() << "查询数据SQL:" << sql;

    if (!query.exec(sql)) {
        qDebug() << "查询表数据失败:" << query.lastError().text();
        return allData;
    }

    QSqlRecord record = query.record();
    int columnCount = record.count();
    qDebug() << "查询到" << query.size() << "行数据，总字段数:" << columnCount;

    int rowNum = 0;
    while (query.next()) {
        QVariantList rowData;
        // 跳过id(0)和page_name(1)，从event_name(2)开始
        for (int i = 2; i < columnCount; ++i) {
            QVariant value = query.value(i);
            rowData.append(value);
        }

        allData.append(QVariant(rowData));
        rowNum++;
    }

    qDebug() << "返回UI数据行数:" << allData.size();
    return allData;
}

QVariantList DatabaseManager::getFirstRowData(int tableIndex)
{
    qDebug() << "DatabaseManager::getFirstRowData, 表索引:" << tableIndex;

    QVariantList rowData;

    if (!openDatabase()) {
        return rowData;
    }

    QString tableName = getTableNameFromIndex(tableIndex);
    QSqlQuery query(m_db);

    QString sql = QString("SELECT * FROM %1 WHERE id = 1").arg(tableName);
    qDebug() << "查询第一行SQL:" << sql;

    if (!query.exec(sql)) {
        // 如果没有id=1的行，获取第一行
        sql = QString("SELECT * FROM %1 ORDER BY id ASC LIMIT 1").arg(tableName);
        if (!query.exec(sql)) {
            qDebug() << "查询第一行数据失败:" << query.lastError().text();
            return rowData;
        }
    }

    if (query.next()) {
        QSqlRecord record = query.record();
        qDebug() << "第一行记录字段数:" << record.count();

        // 获取所有字段值（包括page_name）
        for (int i = 0; i < record.count(); ++i) {
            // 跳过id字段
            if (record.fieldName(i) != "id") {
                rowData.append(query.value(i));
                qDebug() << "第一行字段" << i << record.fieldName(i) << ":" << query.value(i);
            }
        }
    }

    qDebug() << "返回第一行数据:" << rowData;
    return rowData;
}

bool DatabaseManager::addData(int tableIndex, const QVariantList &data)
{
    qDebug() << "DatabaseManager::addData called";
    qDebug() << "表索引:" << tableIndex;
    qDebug() << "传入的UI数据:" << data;

    if (!openDatabase()) {
        qDebug() << "无法打开数据库";
        return false;
    }

    if (data.isEmpty()) {
        qDebug() << "数据为空";
        return false;
    }

    QString tableName = getTableNameFromIndex(tableIndex);
    qDebug() << "表名:" << tableName;

    // 获取表结构，了解字段
    QSqlQuery pragmaQuery(m_db);
    QStringList dbFieldNames;

    if (!pragmaQuery.exec(QString("PRAGMA table_info(%1)").arg(tableName))) {
        qDebug() << "查询表结构失败:" << pragmaQuery.lastError().text();
        return false;
    }

    while (pragmaQuery.next()) {
        QString fieldName = pragmaQuery.value("name").toString();
        if (fieldName != "id") { // 跳过id字段
            dbFieldNames.append(fieldName);
        }
    }

    qDebug() << "数据库字段名:" << dbFieldNames;

    // 验证数据：传入的UI数据应该对应event_name, description, custom_1等字段
    if (data.size() != dbFieldNames.size() - 1) { // 减1是因为有page_name字段
        qDebug() << "数据列数不匹配，数据库字段数:" << dbFieldNames.size()
                 << "UI数据数:" << data.size();
        return false;
    }

    // 获取当前页面的page_name（从第一行）
    QVariantList firstRowData = getFirstRowData(tableIndex);
    QString pageName = "";
    if (firstRowData.size() > 0) {
        pageName = firstRowData[0].toString(); // 第一个是page_name
    }

    qDebug() << "页面名称:" << pageName;

    // 构建插入数据：page_name + UI数据
    QVariantList insertValues;
    insertValues.append(pageName); // 第一个是page_name

    for (const QVariant &value : data) {
        insertValues.append(value); // UI数据
    }

    qDebug() << "完整插入数据:" << insertValues;

    // 构建插入语句（跳过id字段）
    QStringList insertFields = dbFieldNames; // 已经是page_name, event_name, description, custom_1...

    QString placeholders = QString("?, ").repeated(insertFields.size());
    placeholders.chop(2);

    QString sql = QString("INSERT INTO %1 (%2) VALUES (%3)")
                      .arg(tableName)
                      .arg(insertFields.join(", "))
                      .arg(placeholders);

    qDebug() << "插入SQL:" << sql;
    qDebug() << "插入字段:" << insertFields;
    qDebug() << "插入值:" << insertValues;

    QSqlQuery query(m_db);
    if (!query.prepare(sql)) {
        qDebug() << "准备插入语句失败:" << query.lastError().text();
        return false;
    }

    for (const QVariant &value : insertValues) {
        query.addBindValue(value);
    }

    if (!query.exec()) {
        QString error = "插入数据失败: " + query.lastError().text();
        qDebug() << error;
        return false;
    }

    qDebug() << "数据插入成功，插入ID:" << query.lastInsertId();
    emit dataChanged(tableIndex);
    return true;
}

bool DatabaseManager::deleteData(int tableIndex, const QString &eventName)
{
    if (!openDatabase()) {
        return false;
    }

    QString tableName = getTableNameFromIndex(tableIndex);
    QSqlQuery query(m_db);

    QString sql = QString("DELETE FROM %1 WHERE event_name = ?").arg(tableName);

    if (!query.prepare(sql)) {
        qWarning() << "准备删除语句失败:" << query.lastError().text();
        return false;
    }

    query.addBindValue(eventName);

    if (!query.exec()) {
        qWarning() << "删除数据失败:" << query.lastError().text();
        return false;
    }

    int affectedRows = query.numRowsAffected();
    if (affectedRows > 0) {
        emit dataChanged(tableIndex);
        return true;
    }

    return false;
}

bool DatabaseManager::deleteMultipleData(int tableIndex, const QStringList &eventNames)
{
    if (!openDatabase()) {
        return false;
    }

    if (eventNames.isEmpty()) {
        return false;
    }

    QString tableName = getTableNameFromIndex(tableIndex);

    // 构建IN子句的占位符
    QStringList placeholders;
    for (int i = 0; i < eventNames.size(); ++i) {
        placeholders.append("?");
    }

    QString sql = QString("DELETE FROM %1 WHERE event_name IN (%2)")
                      .arg(tableName)
                      .arg(placeholders.join(", "));

    QSqlQuery query(m_db);
    if (!query.prepare(sql)) {
        qWarning() << "准备批量删除语句失败:" << query.lastError().text();
        return false;
    }

    // 绑定参数
    for (const QString &name : eventNames) {
        query.addBindValue(name);
    }

    if (!query.exec()) {
        qWarning() << "批量删除数据失败:" << query.lastError().text();
        return false;
    }

    int affectedRows = query.numRowsAffected();
    if (affectedRows > 0) {
        emit dataChanged(tableIndex);
        return true;
    }

    return false;
}

bool DatabaseManager::createNewTable(const QVariantList &tableDefinition)
{
    qDebug() << "DatabaseManager::createNewTable called";
    qDebug() << "表定义:" << tableDefinition;

    if (!openDatabase()) {
        qDebug() << "无法打开数据库";
        return false;
    }

    if (tableDefinition.size() < 3) {
        qDebug() << "表定义至少需要3个字段";
        return false;
    }

    // 查找可用的表名
    int newIndex = 0;
    QString tableName;
    while (true) {
        tableName = QString("table%1").arg(newIndex);
        QSqlQuery checkQuery(m_db);
        QString checkSQL = QString("SELECT name FROM sqlite_master WHERE type='table' AND name='%1'").arg(tableName);

        if (!checkQuery.exec(checkSQL)) {
            qDebug() << "检查表存在失败:" << checkQuery.lastError().text();
            return false;
        }

        if (!checkQuery.next()) {
            // 找到可用的表名
            break;
        }
        newIndex++;
    }

    qDebug() << "创建新表:" << tableName << "，索引:" << newIndex;

    // 开始事务
    if (!m_db.transaction()) {
        qDebug() << "事务开始失败";
        return false;
    }

    try {
        // 构建表结构
        QStringList fields;
        fields << "id INTEGER PRIMARY KEY AUTOINCREMENT";
        fields << "page_name TEXT NOT NULL";      // 字段1: page_name
        fields << "event_name TEXT NOT NULL";     // 字段2: event_name
        fields << "description TEXT";             // 字段3: description

        // 添加自定义字段（从第4个开始）
        for (int i = 3; i < tableDefinition.size(); ++i) {
            QString fieldName = QString("custom_%1").arg(i - 2);
            fields << fieldName + " TEXT";
            qDebug() << "添加自定义字段:" << fieldName;
        }

        // 创建表
        QString createSQL = QString("CREATE TABLE %1 (%2)")
                                .arg(tableName)
                                .arg(fields.join(", "));

        qDebug() << "创建表SQL:" << createSQL;

        QSqlQuery createQuery(m_db);
        if (!createQuery.exec(createSQL)) {
            qDebug() << "创建表失败:" << createQuery.lastError().text();
            m_db.rollback();
            return false;
        }

        qDebug() << "表创建成功";

        // 插入第一行数据（表头数据）
        // tableDefinition的顺序是: [page_name, event_name, description, custom1, custom2...]
        // 这些值应该作为第一行数据的值存储

        QStringList fieldNames;
        QVariantList fieldValues;

        // 字段名：page_name, event_name, description, custom_1...
        fieldNames << "page_name" << "event_name" << "description";

        // 前3个值：page_name, event_name, description
        for (int i = 0; i < 3 && i < tableDefinition.size(); ++i) {
            fieldValues.append(tableDefinition[i]);
        }

        // 添加自定义字段名和值
        for (int i = 3; i < tableDefinition.size(); ++i) {
            QString fieldName = QString("custom_%1").arg(i - 2);
            fieldNames << fieldName;
            fieldValues.append(tableDefinition[i]);
        }

        qDebug() << "第一行数据 - 字段名:" << fieldNames;
        qDebug() << "第一行数据 - 字段值:" << fieldValues;

        // 构建插入语句
        QString placeholders = QString("?, ").repeated(fieldNames.size());
        placeholders.chop(2);

        QString insertSQL = QString("INSERT INTO %1 (%2) VALUES (%3)")
                                .arg(tableName)
                                .arg(fieldNames.join(", "))
                                .arg(placeholders);

        qDebug() << "插入表头SQL:" << insertSQL;

        QSqlQuery insertQuery(m_db);
        if (!insertQuery.prepare(insertSQL)) {
            qDebug() << "准备插入表头语句失败:" << insertQuery.lastError().text();
            m_db.rollback();
            return false;
        }

        for (const QVariant &value : fieldValues) {
            insertQuery.addBindValue(value);
        }

        if (!insertQuery.exec()) {
            qDebug() << "插入表头数据失败:" << insertQuery.lastError().text();
            m_db.rollback();
            return false;
        }

        qDebug() << "第一行数据（表头）插入成功，插入ID:" << insertQuery.lastInsertId();

        // 提交事务
        if (!m_db.commit()) {
            qDebug() << "提交事务失败";
            m_db.rollback();
            return false;
        }

        qDebug() << "新表创建完成，发出tableCreated信号，索引:" << newIndex;
        emit tableCreated(newIndex);
        return true;

    } catch (...) {
        qDebug() << "创建表时发生异常";
        m_db.rollback();
        return false;
    }
}

bool DatabaseManager::deleteTable(int tableIndex)
{
    if (!openDatabase()) {
        return false;
    }

    QString tableName = getTableNameFromIndex(tableIndex);

    // 开始事务
    if (!m_db.transaction()) {
        return false;
    }

    QString sql = QString("DROP TABLE IF EXISTS %1").arg(tableName);
    QSqlQuery query(m_db);

    if (!query.exec(sql)) {
        m_db.rollback();
        return false;
    }

    // 提交事务
    if (!m_db.commit()) {
        m_db.rollback();
        return false;
    }

    emit tableDeleted(tableIndex);
    return true;
}

int DatabaseManager::getTableCount() const
{
    if (!m_db.isOpen()) {
        return 0;
    }

    QSqlQuery query(m_db);
    query.exec("SELECT name FROM sqlite_master WHERE type='table' AND name LIKE 'table%'");

    int count = 0;
    while (query.next()) {
        count++;
    }

    return count;
}

QString DatabaseManager::getTableName(int tableIndex)
{
    return getTableNameFromIndex(tableIndex);
}

QString DatabaseManager::getTableNameFromIndex(int index) const
{
    return QString("table%1").arg(index);
}
