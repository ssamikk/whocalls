#include "callmodel.h"
#include <QtConcurrent>
#include "csvload.h"
#include "csvsaver.h"

CallModel::CallModel(QObject *parent)
    : QAbstractItemModel{parent}
{}

QModelIndex CallModel::index(int row, int column, const QModelIndex &parent) const {
    if (parent.isValid()) return QModelIndex();
    return createIndex(row, column);
}

QModelIndex CallModel::parent(const QModelIndex &index) const {
    return QModelIndex();
}

int CallModel::rowCount(const QModelIndex &) const
{
    return rowData.size();
}

int CallModel::columnCount(const QModelIndex &) const
{
    return 6;
}

QVariant CallModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
        switch (section) {
        case 0: return "Длительность";
        case 1: return "Дата";
        case 2: return "Номер А";
        case 3: return "Номер В";
        case 4: return "Завершен";
        case 5: return "Выбрано";
        }
    }
    return QVariant();
}

QVariant CallModel::data(const QModelIndex &index, int role) const
{
    if (index.isValid() && index.column() < columnCount() && index.row() < rowData.size()) {
        Call call = rowData[index.row()];
        switch (role) {
        case Qt::DisplayRole:
            switch (index.column()) {
            case 0:
                return QString::number(call.getDuration());
            case 1:
                return call.getDateTime();
            case 2:
                return call.getNumberA();
            case 3:
                return call.getNumberB();
            case 4:
                return call.getCompleted();
            default:
                break;
            }
        case Qt::UserRole + 1:
            return call.getSelected();
        default:
            break;
        }
    }

    return QVariant();
}

bool CallModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (index.isValid() && index.column() < columnCount() && index.row() < rowData.size()) {
        if (role == Qt::UserRole +1) {
            rowData[index.row()].setSelected(value.toBool());
            emit dataChanged(index, index, {role});
            return true;
        } else if (role == Qt::EditRole || role == Qt::DisplayRole){
            switch (index.column()) {
            case 0:
                rowData[index.row()].setDuration(value.toUInt());
                break;
            case 1:{
                qDebug()<<value.toString();
                QDateTime dt = QDateTime::fromString(value.toString(), "yyyy.MM.dd hh:mm");
                if (dt.isValid()) {
                    rowData[index.row()].setDateTime(dt);
                }
                break;
            }
            case 2: {
                rowData[index.row()].setNumberA(value.toString());
                break;
            }
            case 3:{
                rowData[index.row()].setNumberB(value.toString());
                break;
            }
            case 4:{
                rowData[index.row()].setCompleted(value.toBool());
            }
            default:
                break;
            }
            emit dataChanged(index, index, {role});
            return true;
        }
    }
    return false;
}

QHash<int, QByteArray> CallModel::roleNames() const
{
    return { {Qt::DisplayRole, "display"}, {Qt::EditRole, "edit"}, {Qt::UserRole + 1, "selected"} };
}

Qt::ItemFlags CallModel::flags(const QModelIndex &index) const
{
    return Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsEditable;
}

void CallModel::loadAsync(const QString &path) {
    if (m_watcher.isRunning()){
        emit loadingFinished();
        return;
    }
    connect(&m_watcher, &QFutureWatcher<std::vector<QStringList>>::finished, this, [this]() {
        beginResetModel();
        rowData = m_watcher.result();
        endResetModel();
        emit loadingFinished();
    });

    auto future = QtConcurrent::run(&CSVLoad::load, path);
    m_watcher.setFuture(future);
}

void CallModel::saveAsync(const QString &path) {
    std::vector<Call> selectedData;
    for (const auto &call : rowData) {
        if (call.getSelected()) {
            selectedData.push_back(call);
        }
    }

    if (selectedData.empty()){
        emit saveFinished();
        return;
    }
    auto future = QtConcurrent::run(&CSVSaver::saveToFile, path, selectedData);

    auto watcher = new QFutureWatcher<bool>(this);
    connect(watcher, &QFutureWatcher<bool>::finished, this, [this, watcher]() {
        emit saveFinished();
        watcher->deleteLater();
    });
    watcher->setFuture(future);
}
