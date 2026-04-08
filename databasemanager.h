#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariantList>

class DatabaseManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool isOpen READ isOpen NOTIFY databaseStatusChanged)

public:
    explicit DatabaseManager(QObject *parent = nullptr);
    ~DatabaseManager();

    Q_INVOKABLE bool initializeDatabase();
    Q_INVOKABLE bool isOpen() const;

    Q_INVOKABLE QVariantList getTableHeaders(int tableIndex);
    Q_INVOKABLE QVariantList getTableData(int tableIndex);
    Q_INVOKABLE QVariantList getFirstRowData(int tableIndex);

    Q_INVOKABLE bool addData(int tableIndex, const QVariantList &data);
    Q_INVOKABLE bool deleteData(int tableIndex, const QString &eventName);
    Q_INVOKABLE bool deleteMultipleData(int tableIndex, const QStringList &eventNames);

    Q_INVOKABLE bool createNewTable(const QVariantList &tableDefinition);
    Q_INVOKABLE bool deleteTable(int tableIndex);

    Q_INVOKABLE int getTableCount() const;
    Q_INVOKABLE QString getTableName(int tableIndex);

signals:
    void databaseStatusChanged(bool isOpen);
    void errorOccurred(const QString &errorMessage);
    void dataChanged(int tableIndex);
    void tableCreated(int newTableIndex);
    void tableDeleted(int deletedTableIndex);

private:
    QSqlDatabase m_db;
    QString m_dbPath;
    bool m_isInitialized = false;

    bool openDatabase();
    void createDefaultTable();
    QString getTableNameFromIndex(int index) const;
};

#endif
