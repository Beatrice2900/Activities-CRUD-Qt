//
// Created by Beatrice on 6/4/26.
//

#ifndef LAB6_TABELMODEL_H
#define LAB6_TABELMODEL_H
#include <QAbstractTableModel>
#include <vector>
#include "domain.h"

class TableModel : public QAbstractTableModel {
private:
    std::vector<activitate> activitati;
public:
    TableModel(QObject* parent = nullptr);

    void setActivitati(const std::vector<activitate>& activitatiNoi);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;

    int columnCount(const QModelIndex& parent = QModelIndex()) const override;

    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;

    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
};



#endif //LAB6_TABELMODEL_H
