#ifndef CALLMODEL_H
#define CALLMODEL_H

#include <QAbstractTableModel>
#include <QFutureWatcher>
#include <QQmlEngine>
#include "call.h"

class CallModel : public QAbstractItemModel
{
    Q_OBJECT
public:

    explicit CallModel(QObject *parent = nullptr);

    QModelIndex index(int row, int column, const QModelIndex &parent) const override;

    QModelIndex parent(const QModelIndex &index) const override;

    int rowCount(const QModelIndex & = QModelIndex()) const override;


    int columnCount(const QModelIndex & = QModelIndex()) const override;

    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    QVariant data(const QModelIndex &index, int role) const override;

    bool setData(const QModelIndex &index, const QVariant &value, int role) override;

    QHash<int, QByteArray> roleNames() const override;

    Qt::ItemFlags flags(const QModelIndex &index) const override;

    Q_INVOKABLE void loadAsync(const QString &path);

    Q_INVOKABLE void saveAsync(const QString &path);

signals:
    void loadingFinished();
    void saveFinished();

private:
    std::vector<Call> rowData;
    QFutureWatcher<std::vector<Call>> m_watcher;
};

#endif // CALLMODEL_H
