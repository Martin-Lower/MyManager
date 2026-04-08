#ifndef BUSINESSLOGIC_H
#define BUSINESSLOGIC_H

#include <QObject>
#include <QVariantList>
#include <QStringList>

#include "DatabaseManager.h"
#include "DataModel.h"
#include "PageManager.h"

class BusinessLogic : public QObject
{
    Q_OBJECT
    Q_PROPERTY(DatabaseManager* databaseManager READ databaseManager WRITE setDatabaseManager NOTIFY databaseManagerChanged)
    Q_PROPERTY(PageManager* pageManager READ pageManager WRITE setPageManager NOTIFY pageManagerChanged)
    Q_PROPERTY(DataModel* currentDataModel READ currentDataModel WRITE setCurrentDataModel NOTIFY currentDataModelChanged)

public:
    explicit BusinessLogic(QObject *parent = nullptr);

    // Getter/Setter
    DatabaseManager* databaseManager() const;
    void setDatabaseManager(DatabaseManager* manager);

    PageManager* pageManager() const;
    void setPageManager(PageManager* manager);

    DataModel* currentDataModel() const;
    void setCurrentDataModel(DataModel* model);

    // 业务方法
    Q_INVOKABLE bool addData(const QVariantList &data);
    Q_INVOKABLE bool deleteData(const QString &eventName);
    Q_INVOKABLE bool deleteMultipleData(const QStringList &eventNames);
    Q_INVOKABLE bool createPage(const QString &pageName, const QVariantList &headers);
    Q_INVOKABLE bool deleteCurrentPage();
    Q_INVOKABLE void loadPageData(int pageIndex);
    Q_INVOKABLE void refreshCurrentPage();

signals:
    void databaseManagerChanged();
    void pageManagerChanged();
    void currentDataModelChanged();
    void operationCompleted(bool success, const QString &message);
    void pageDataLoaded(int pageIndex);

private:
    DatabaseManager* m_databaseManager = nullptr;
    PageManager* m_pageManager = nullptr;
    DataModel* m_currentDataModel = nullptr;
    int m_currentPageIndex = -1;
};

#endif // BUSINESSLOGIC_H
