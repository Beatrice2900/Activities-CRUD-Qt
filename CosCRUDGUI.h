//
// Created by Beatrice on 5/26/26.
//

#ifndef LAB6_COSCRUDGUI_H
#define LAB6_COSCRUDGUI_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include "Observer.h"
#include "service.h"

class CosCRUDGUI: public QWidget, public Observer {
private:
    service& srv;

    QTableWidget* ViewTable;
    QPushButton* btnGolire;
    QPushButton* btnGenerare;
    QLineEdit* txtNumarGenereaza;

    void initGUI();
    void connectSignalsSlots();
public:

    //constructor
    CosCRUDGUI(service& srv);

    void update() override;

    //destructor
    ~CosCRUDGUI() override;
};



#endif //LAB6_COSCRUDGUI_H
