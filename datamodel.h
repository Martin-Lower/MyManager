#ifndef DATAMODEL_H
#define DATAMODEL_H

#include <QAbstractTableModel>
#include <QVector>
#include <QStringList>

class DataModel : public QAbstractTableModel
{
    Q_OBJECT
    Q_PROPERTY(int columnCount READ columnCount NOTIFY columnCountChanged)
    Q_PROPERTY(int rowCount READ rowCount NOTIFY rowCountChanged)

public:
    explicit DataModel(QObject *parent = nullptr);

    // QAbstractTableModel overrides
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;


    QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex()) const override;

    Q_INVOKABLE void setTableData(const QVariantList &headers,
                                  const QVariantList &data);
    Q_INVOKABLE void clearData();
    Q_INVOKABLE QVariant getData(int row, int column) const;
    Q_INVOKABLE void addRow(const QVariantList &rowData);
    Q_INVOKABLE void removeRow(int row);
    Q_INVOKABLE void removeRows(const QList<int> &rows);
    Qt::ItemFlags flags(const QModelIndex &index) const override;

signals:
    void columnCountChanged();
    void rowCountChanged();

private:
    QVector<QStringList> m_data;
    QStringList m_headers;
};
#endif
