#include <QtWidgets/QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QIcon>
#include <QMessageBox>
#include <QDebug>
#include <QJSEngine>

#include "DatabaseManager.h"
#include "DataModel.h"
#include "PageManager.h"
#include "AppConfig.h"
#include "InstanceChecker.h"
#include "BusinessLogic.h"

int main(int argc, char *argv[])
{
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setApplicationName("DataManagerApp");
    QApplication::setOrganizationName("MyCompany");
    QApplication::setOrganizationDomain("mycompany.com");

    QApplication app(argc, argv);

    // 检查是否已有实例运行
    InstanceChecker instanceChecker;
    bool isFirstInstance = instanceChecker.checkInstance();

    if (!isFirstInstance) {
        QMessageBox::warning(nullptr, "警告", "应用程序已在运行。");
        return 0;
    }

    // 注册 C++ 类型到 QML
    qmlRegisterType<DataModel>("DataManager", 1, 0, "DataModel");
    qmlRegisterType<BusinessLogic>("DataManager", 1, 0, "BusinessLogic");
    qmlRegisterType<PageManager>("DataManager", 1, 0, "PageManager");
    qmlRegisterType<DatabaseManager>("DataManager", 1, 0, "DatabaseManager");

    // 创建单例管理器
    DatabaseManager* dbManager = new DatabaseManager(&app);
    PageManager* pageManager = new PageManager(&app);
    AppConfig* appConfig = &AppConfig::instance();
    BusinessLogic* businessLogic = new BusinessLogic(&app);

    // 设置业务逻辑的依赖
    businessLogic->setDatabaseManager(dbManager);
    businessLogic->setPageManager(pageManager);

    // 创建数据模型
    DataModel* dataModel = new DataModel(&app);
    businessLogic->setCurrentDataModel(dataModel);

    // 创建QJS引擎
    QJSEngine* qjsengine = new QJSEngine(&app);
    qjsengine->installExtensions(QJSEngine::AllExtensions);


    // 使用 QML 引擎
    QQmlApplicationEngine engine;

    // 将单例对象暴露给 QML
    engine.rootContext()->setContextProperty("databaseManager", dbManager);
    engine.rootContext()->setContextProperty("pageManager", pageManager);
    engine.rootContext()->setContextProperty("appConfig", appConfig);
    engine.rootContext()->setContextProperty("businessLogic", businessLogic);
    engine.rootContext()->setContextProperty("dataModelInstance", dataModel);

    // 设置应用程序图标
    QApplication::setWindowIcon(QIcon(":/title.ico"));

    // 直接从资源文件加载 QML - 这是关键修改！
    const QUrl mainQmlUrl(QStringLiteral("qrc:/Main.qml"));

    qDebug() << "加载 QML URL:" << mainQmlUrl;

    engine.load(mainQmlUrl);

    // 检查加载结果
    if (engine.rootObjects().isEmpty()) {
        qDebug() << "QML 加载失败!";
        return -1;
    }

    qDebug() << "QML 加载成功!";

    return app.exec();
}
