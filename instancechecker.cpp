#include "InstanceChecker.h"
#include <QCoreApplication>
#include <QDebug>
#include <QDateTime>

InstanceChecker::InstanceChecker(QObject *parent)
    : QObject(parent)
    , m_isFirstInstance(false)
    , m_isLocked(false)
{
    // 使用应用名称和时间戳作为唯一标识
    QString appName = QCoreApplication::applicationName();
    if (appName.isEmpty()) {
        appName = "DataManagerApp";
    }

    // 添加时间戳，避免重启后检测错误
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd");
    m_uniqueKey = QString("%1_%2").arg(appName).arg(timestamp);

    m_sharedMemory = new QSharedMemory(m_uniqueKey, this);

    qDebug() << "InstanceChecker initialized with key:" << m_uniqueKey;
}

InstanceChecker::~InstanceChecker()
{
    // 只在主实例释放时清理共享内存
    if (m_isLocked && m_isFirstInstance) {
        if (m_sharedMemory->isAttached()) {
            m_sharedMemory->detach();
        }
        m_isLocked = false;
        qDebug() << "InstanceChecker: Shared memory released";
    }
}

bool InstanceChecker::checkInstance()
{
    qDebug() << "Checking for existing instance...";

    // 尝试附加到现有的共享内存
    if (m_sharedMemory->attach()) {
        qDebug() << "Found existing instance!";
        m_sharedMemory->detach();
        m_isFirstInstance = false;
        emit alreadyRunning();
        emit instanceCheckComplete(false);
        return false;
    }

    // 创建新的共享内存
    if (!m_sharedMemory->create(1)) {
        QSharedMemory::SharedMemoryError error = m_sharedMemory->error();
        QString errorMsg;

        switch (error) {
        case QSharedMemory::AlreadyExists:
            errorMsg = "Instance already exists";
            m_isFirstInstance = false;
            break;
        case QSharedMemory::LockError:
            errorMsg = "Lock error";
            m_isFirstInstance = false;
            break;
        case QSharedMemory::OutOfResources:
            errorMsg = "Out of resources";
            m_isFirstInstance = false;
            break;
        default:
            errorMsg = QString("Unknown error: %1").arg(m_sharedMemory->errorString());
            m_isFirstInstance = false;
            break;
        }

        qDebug() << "Failed to create shared memory:" << errorMsg;
        emit checkFailed(errorMsg);
        emit instanceCheckComplete(false);
        return false;
    }

    qDebug() << "This is the first instance!";
    m_isFirstInstance = true;
    m_isLocked = true;
    emit instanceCheckComplete(true);
    return true;
}
