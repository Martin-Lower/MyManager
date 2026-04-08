#include "DataModel.h"
#include <QDebug>

DataModel::DataModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

int DataModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_data.size();
}

int DataModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_headers.size();
}

QVariant DataModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() ||
        index.row() >= m_data.size() ||
        index.column() >= m_headers.size()) {
        return QVariant();
    }

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        if (index.row() < m_data.size() &&
            index.column() < m_data[index.row()].size()) {
            QString value = m_data[index.row()][index.column()];
            return value;
        }
    }

    return QVariant();
}

QVariant DataModel::headerData(int section, Qt::Orientation orientation,
                               int role) const
{
    if (role != Qt::DisplayRole) {
        return QVariant();
    }

    if (orientation == Qt::Horizontal) {
        if (section < m_headers.size()) {
            return m_headers[section];
        }
    } else if (orientation == Qt::Vertical) {
        return QString::number(section + 1);
    }

    return QVariant();
}

QModelIndex DataModel::index(int row, int column, const QModelIndex &parent) const
{
    Q_UNUSED(parent)

    if (row >= 0 && row < rowCount() &&
        column >= 0 && column < columnCount()) {
        return createIndex(row, column);
    }

    return QModelIndex();
}

void DataModel::setTableData(const QVariantList &headers, const QVariantList &data)
{
    qDebug() << "DataModel::setTableData called";
    qDebug() << "收到表头数量:" << headers.size();
    qDebug() << "收到数据行数:" << data.size();

    if (data.size() > 0) {
        qDebug() << "第一行数据类型:" << data[0].typeName();
        qDebug() << "第一行数据:" << data[0];
    }

    beginResetModel();

    m_headers.clear();
    m_data.clear();

    // 设置表头
    for (const QVariant &header : headers) {
        QString headerStr = header.toString();
        m_headers.append(headerStr);
        qDebug() << "添加表头:" << headerStr;
    }

    // 设置数据
    for (const QVariant &rowVariant : data) {
        QStringList rowData;

        // 检查数据类型
        if (rowVariant.canConvert<QVariantList>()) {
            // 如果已经是QVariantList
            QVariantList rowList = rowVariant.toList();
            qDebug() << "处理行数据，列数:" << rowList.size();

            for (const QVariant &cell : rowList) {
                rowData.append(cell.toString());
                qDebug() << "单元格数据:" << cell.toString();
            }
        } else {
            // 如果是其他类型，尝试直接转换
            rowData.append(rowVariant.toString());
            qDebug() << "单单元格行数据:" << rowVariant.toString();
        }

        m_data.append(rowData);

        if (m_data.size() == 1) {
            qDebug() << "第一行处理后数据:" << rowData;
        }
    }

    endResetModel();

    qDebug() << "数据模型更新完成，行数:" << rowCount() << "，列数:" << columnCount();
    emit columnCountChanged();
    emit rowCountChanged();
}

void DataModel::clearData()
{
    beginResetModel();

    m_headers.clear();
    m_data.clear();

    endResetModel();

    emit columnCountChanged();
    emit rowCountChanged();
}

QVariant DataModel::getData(int row, int column) const
{
    if (row >= 0 && row < m_data.size() &&
        column >= 0 && column < m_headers.size()) {

        if (row < m_data.size() && column < m_data[row].size()) {
            QString value = m_data[row][column];
            qDebug() << "DataModel::getData - 获取数据[" << row << "][" << column << "]:" << value;
            return value;
        } else {
            qDebug() << "DataModel::getData - 索引越界，行:" << row << "列:" << column;
        }
    }
    return QVariant();
}

void DataModel::addRow(const QVariantList &rowData)
{
    if (rowData.size() != m_headers.size()) {
        qWarning() << "新增行数据列数不匹配";
        return;
    }

    beginInsertRows(QModelIndex(), m_data.size(), m_data.size());

    QStringList newRow;
    for (const QVariant &cell : rowData) {
        newRow.append(cell.toString());
    }

    m_data.append(newRow);

    endInsertRows();

    emit rowCountChanged();
}

void DataModel::removeRow(int row)
{
    if (row < 0 || row >= m_data.size()) {
        qWarning() << "删除行索引无效:" << row;
        return;
    }

    beginRemoveRows(QModelIndex(), row, row);

    m_data.removeAt(row);

    endRemoveRows();

    emit rowCountChanged();
}

void DataModel::removeRows(const QList<int> &rows)
{
    if (rows.isEmpty()) {
        return;
    }

    // 按降序排序，从后往前删除
    QList<int> sortedRows = rows;
    std::sort(sortedRows.begin(), sortedRows.end(), std::greater<int>());

    for (int row : sortedRows) {
        if (row >= 0 && row < m_data.size()) {
            beginRemoveRows(QModelIndex(), row, row);
            m_data.removeAt(row);
            endRemoveRows();
        }
    }

    emit rowCountChanged();
}

Qt::ItemFlags DataModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    // 显式声明：该项已启用，可被选择，可被编辑
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable;
}
