#ifndef INSTANCECHECKER_H
#define INSTANCECHECKER_H

#include <QObject>
#include <QSharedMemory>
#include <QSystemSemaphore>

class InstanceChecker : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool isFirstInstance READ isFirstInstance NOTIFY instanceCheckComplete)

public:
    explicit InstanceChecker(QObject *parent = nullptr);
    ~InstanceChecker();

    Q_INVOKABLE bool checkInstance();
    bool isFirstInstance() const { return m_isFirstInstance; }

signals:
    void instanceCheckComplete(bool isFirstInstance);
    void alreadyRunning();
    void checkFailed(const QString &error);

private:
    QSharedMemory *m_sharedMemory;
    QString m_uniqueKey;
    bool m_isFirstInstance;
    bool m_isLocked;
};

#endif // INSTANCECHECKER_H
