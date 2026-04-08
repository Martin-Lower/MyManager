#ifndef PAGEMANAGER_H
#define PAGEMANAGER_H

#include <QObject>
#include <QVector>
#include <QMap>

class PageManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int currentPageIndex READ currentPageIndex
                   WRITE setCurrentPageIndex NOTIFY currentPageIndexChanged)
    Q_PROPERTY(int pageCount READ pageCount NOTIFY pageCountChanged)
    Q_PROPERTY(QStringList pageNames READ pageNames NOTIFY pageNamesChanged)

public:
    explicit PageManager(QObject *parent = nullptr);

    Q_INVOKABLE void addPage(const QString &pageName,
                             const QStringList &headers);
    Q_INVOKABLE void removePage(int pageIndex);
    Q_INVOKABLE void updatePage(int pageIndex,
                                const QString &pageName,
                                const QStringList &headers);

    int currentPageIndex() const;
    void setCurrentPageIndex(int index);

    int pageCount() const;
    QStringList pageNames() const;

    Q_INVOKABLE QStringList getPageHeaders(int pageIndex) const;
    Q_INVOKABLE QString getPageName(int pageIndex) const;

signals:
    void currentPageIndexChanged();
    void pageCountChanged();
    void pageNamesChanged();
    void pageAdded(int index, const QString &name);
    void pageRemoved(int index);

private:
    struct PageInfo {
        QString name;
        QStringList headers;
    };

    QVector<PageInfo> m_pages;
    int m_currentPageIndex = 0;
};
#endif
