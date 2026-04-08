#ifndef APPCONFIG_H
#define APPCONFIG_H

#include <QObject>
#include <QSettings>

class AppConfig : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int currentPageIndex READ currentPageIndex
                   WRITE setCurrentPageIndex NOTIFY currentPageIndexChanged)
    Q_PROPERTY(bool isFirstRun READ isFirstRun NOTIFY isFirstRunChanged)

public:
    static AppConfig &instance();

    int currentPageIndex() const;
    void setCurrentPageIndex(int index);

    bool isFirstRun() const;
    void setFirstRun(bool firstRun);

    Q_INVOKABLE void save();
    Q_INVOKABLE void load();

signals:
    void currentPageIndexChanged();
    void isFirstRunChanged();

private:
    explicit AppConfig(QObject *parent = nullptr);

    QSettings m_settings;
    int m_currentPageIndex;
    bool m_isFirstRun;
};

#endif // APPCONFIG_H
