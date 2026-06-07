//
// Created by Beatrice on 5/26/26.
//

#include "CosCRUDGUI.h"

CosCRUDGUI::CosCRUDGUI(service& srv): srv{srv} {
    initGUI();
    connectSignalsSlots();

    srv.addObserver(this);

    this->update();
}

void CosCRUDGUI::initGUI() {
    QVBoxLayout* lyMain = new QVBoxLayout;

    ViewTable = new  QTableWidget();
    ViewTable->setColumnCount(4);
    ViewTable->setHorizontalHeaderLabels({"Titlu", "Descriere", "Tip", "Durata"});
    btnGolire = new QPushButton("Goleste Cos");


    lyMain->addWidget(ViewTable);
    lyMain->addWidget(btnGolire);
    //lyMain->addWidget(btnGenerare);

    QFormLayout* lyActiune = new QFormLayout;

    txtNumarGenereaza = new QLineEdit;
    btnGenerare = new QPushButton("Generare Cos");
    QHBoxLayout* lyGenereaza = new QHBoxLayout;
    lyGenereaza->addWidget(txtNumarGenereaza);
    lyGenereaza->addWidget(btnGenerare);

    lyActiune->addRow("Nr activitati: ", lyGenereaza);

    lyMain->addLayout(lyActiune);

    this->setLayout(lyMain);
}

void CosCRUDGUI::connectSignalsSlots() {
    QObject::connect(btnGolire, &QPushButton::clicked, this, [this]() {
        try {
            srv.goleste_cos();
        }catch (const std::exception& ex) {
            QMessageBox::warning(this, "Eroare", ex.what());
        }
    });

    QObject::connect(btnGenerare, &QPushButton::clicked, this, [this]() {
        QString txtNumar = txtNumarGenereaza->text();

        if (txtNumar.isEmpty()) {
            QMessageBox::warning(this, "Atentie", "Introdu un numar");
            return;
        }
        int numar = txtNumar.toInt();
        try {
            srv.genereaza_cos_aleator(numar);
            txtNumarGenereaza->clear();
        }catch (const std::exception& ex) {
            QMessageBox::warning(this, "Eroare", QString::fromStdString(ex.what()));
        }
    });
}

void CosCRUDGUI::update() {
    ViewTable->clearContents();
    const auto& cos = srv.get_cos_curent();

    ViewTable->setRowCount(cos.size());

    int linie = 0;
    for (const auto& act: cos) {
        ViewTable->setItem(linie, 0, new QTableWidgetItem(QString::fromStdString(act.get_titlu())));
        ViewTable->setItem(linie, 1, new QTableWidgetItem(QString::fromStdString(act.get_descriere())));
        ViewTable->setItem(linie, 2, new QTableWidgetItem(QString::fromStdString(act.get_tip())));
        ViewTable->setItem(linie, 3, new QTableWidgetItem(QString::number(act.get_durata())));
        linie++;
    }
}

CosCRUDGUI::~CosCRUDGUI() {
    srv.removeObserver(this);
}