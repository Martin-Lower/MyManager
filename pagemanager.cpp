#include "PageManager.h"
#include <QDebug>

PageManager::PageManager(QObject *parent)
    : QObject(parent)
    , m_currentPageIndex(0)
{
}

void PageManager::addPage(const QString &pageName, const QStringList &headers)
{
    PageInfo pageInfo;
    pageInfo.name = pageName;
    pageInfo.headers = headers;

    m_pages.append(pageInfo);



    emit pageCountChanged();
    emit pageNamesChanged();
    emit pageAdded(m_pages.size() - 1, pageName);
}

void PageManager::removePage(int pageIndex)
{
    if (pageIndex < 0 || pageIndex >= m_pages.size()) {
        return;
    }

    m_pages.removeAt(pageIndex);

    // 调整当前页面索引
    if (m_pages.isEmpty()) {
        m_currentPageIndex = -1;
        emit currentPageIndexChanged();
    } else if (pageIndex <= m_currentPageIndex) {
        if (m_currentPageIndex > 0) {
            m_currentPageIndex--;
            emit currentPageIndexChanged();
        }
    }

    emit pageCountChanged();
    emit pageNamesChanged();
    emit pageRemoved(pageIndex);
}

void PageManager::updatePage(int pageIndex, const QString &pageName,
                             const QStringList &headers)
{
    if (pageIndex < 0 || pageIndex >= m_pages.size()) {
        return;
    }

    m_pages[pageIndex].name = pageName;
    m_pages[pageIndex].headers = headers;

    emit pageNamesChanged();
}

int PageManager::currentPageIndex() const
{
    return m_currentPageIndex;
}

void PageManager::setCurrentPageIndex(int index)
{
    if (index != m_currentPageIndex && index >= 0 && index < m_pages.size()) {
        m_currentPageIndex = index;
        emit currentPageIndexChanged();
    }
}

int PageManager::pageCount() const
{
    return m_pages.size();
}

QStringList PageManager::pageNames() const
{
    QStringList names;
    for (const PageInfo &page : m_pages) {
        names.append(page.name);
    }
    return names;
}

QStringList PageManager::getPageHeaders(int pageIndex) const
{
    if (pageIndex >= 0 && pageIndex < m_pages.size()) {
        return m_pages[pageIndex].headers;
    }
    return QStringList();
}

QString PageManager::getPageName(int pageIndex) const
{
    if (pageIndex >= 0 && pageIndex < m_pages.size()) {
        return m_pages[pageIndex].name;
    }
    return QString();
}
