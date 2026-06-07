//
// Created by Beatrice on 5/5/26.
//

#ifndef LAB6_GUI_H
#define LAB6_GUI_H
#include <QWidget> //toata fereastra
#include <QTableView>
#include <QHeaderView>
//#include <QListWidget> //fereastra alba mare
#include <QLabel> //cuvintele din dreapta
#include <QLineEdit> //casutele din dreapta
#include <QPushButton> //butoane pe care pot apasa
#include <QHBoxLayout> //imparte ecranul orizontal
#include <QVBoxLayout>
#include <QFormLayout>
#include "service.h"
#include "TabelModel.h"

class GUI: public QWidget {
private:
    service& srv;

    QTableView* tabelActivitati;
    TableModel* modelActivitati;

    QLineEdit* txtTitlu;
    QLineEdit* txtDescriere;
    QLineEdit* txtTip;
    QLineEdit* txtDurata;

    QPushButton* btnFiltrareDescriere;
    QPushButton* btnFiltrareTip;
    QPushButton* btnReload;

    QPushButton* btnAdauga;
    QPushButton* btnSterge;
    QPushButton* btnModifica;
    QPushButton* btnCauta;
    QPushButton* btnUndo;
    QPushButton* btnSortareTitlu;
    QPushButton* btnSortareDescriere;
    QPushButton* btnSortareTipDurata;

    QPushButton* btnDeschideCos;

    QPushButton* btnAdaugaCos;
    QPushButton* btnGolesteCos;
    QLineEdit* txtNrGenerareCos;
    QPushButton* btnGenerareCos;

    QPushButton* btnOpenCosCRUD;
    QPushButton* btnOpenCosReadOnly;

    QVBoxLayout* lyButoaneDinamice;

    void initGUI();
    void connectSignalsSlots();
    void loadData();
    void adaugaButoaneDinamice();
public:
    GUI(service& srv): srv{srv} {
        initGUI();
        connectSignalsSlots();
        loadData();
        adaugaButoaneDinamice();
    }
};


#endif //LAB6_GUI_H