#include "mysortfilterproxymodel.h"

MySortFilterProxyModel::MySortFilterProxyModel(QObject *parent)
    : QSortFilterProxyModel(parent)
{}

void MySortFilterProxyModel::sortByColumn(int column, Qt::SortOrder order){
    QSortFilterProxyModel::sort(column, order);
}