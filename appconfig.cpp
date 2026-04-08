#include "AppConfig.h"
#include <QDebug>

AppConfig::AppConfig(QObject *parent)
    : QObject(parent)
    , m_settings("MyCompany", "MyAccounter")
{
    // 构造函数中加载配置
    m_currentPageIndex = m_settings.value("page_index", 0).toInt();
    m_isFirstRun = m_settings.value("init_var", true).toBool();
}

AppConfig& AppConfig::instance()
{
    static AppConfig instance;
    return instance;
}

int AppConfig::currentPageIndex() const
{
    return m_currentPageIndex;
}

void AppConfig::setCurrentPageIndex(int index)
{
    if (m_currentPageIndex != index) {
        m_currentPageIndex = index;
        emit currentPageIndexChanged();
    }
}

bool AppConfig::isFirstRun() const
{
    return m_isFirstRun;
}

void AppConfig::setFirstRun(bool firstRun)
{
    if (m_isFirstRun != firstRun) {
        m_isFirstRun = firstRun;
        emit isFirstRunChanged();
    }
}

void AppConfig::save()
{
    m_settings.setValue("page_index", m_currentPageIndex);
    m_settings.setValue("init_var", m_isFirstRun);
    m_settings.sync();
    qDebug() << "配置已保存: page_index =" << m_currentPageIndex
             << ", init_var =" << m_isFirstRun;
}

void AppConfig::load()
{
    m_currentPageIndex = m_settings.value("page_index", 0).toInt();
    m_isFirstRun = m_settings.value("init_var", true).toBool();

    emit currentPageIndexChanged();
    emit isFirstRunChanged();

    qDebug() << "配置已加载: page_index =" << m_currentPageIndex
             << ", init_var =" << m_isFirstRun;
}
