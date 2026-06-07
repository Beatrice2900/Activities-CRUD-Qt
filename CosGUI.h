//
// Created by Beatrice on 5/7/26.
//

#ifndef LAB6_COSGUI_H
#define LAB6_COSGUI_H
#include <QWidget>
#include <QListWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include "service.h"
#include "Observer.h"

class CosGUI: public QWidget, public Observer {
    Q_OBJECT
private:
    service& srv;

    QListWidget* listaCos;
    QLineEdit* txtTitlu;
    QPushButton* btnAdaugaCos;
    QPushButton* btnGolesteCos;

    QLineEdit* txtNumarGenereaza;
    QPushButton* btnGenereazaCos;

    QLineEdit* txtNumeExport;
    QPushButton* btnExportaCos;

    void initGUI();
    void loadData();
    void connectSignalsSlots();
public:
    CosGUI(service& srv);

    void update() override;
    ~CosGUI() override;
};

#endif //LAB6_COSGUI_H