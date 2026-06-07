//
// Created by Beatrice on 6/4/26.
//
#include "TabelModel.h"

TableModel::TableModel(QObject* parent): QAbstractTableModel(parent) {

}

void TableModel::setActivitati(const std::vector<activitate>& activitatiNoi) {
    beginResetModel();
    this->activitati = activitatiNoi;
    endResetModel();
}

int TableModel::rowCount(const QModelIndex& parent) const {
    return activitati.size();
}

int TableModel::columnCount(const QModelIndex& parent) const {
    return 4;
}

QVariant TableModel::data(const QModelIndex& index, int role) const {
    if (role == Qt::DisplayRole) {
        const activitate& act = activitati[index.row()];
        
        switch (index.column()) {
            case 0: return QString::fromStdString(act.get_titlu());
            case 1: return QString::fromStdString(act.get_descriere());
            case 2: return QString::fromStdString(act.get_tip());
            case 3: return QString::number(act.get_durata());
            default: break;
        }
    }
    return QVariant();
}

QVariant TableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
        switch (section) {
            case 0: return "Titlu";
            case 1: return "Descriere";
            case 2: return "Tip";
            case 3: return "Durata";
            default: break;
        }
    }
    return QVariant();
}