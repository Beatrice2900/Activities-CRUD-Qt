#include "GUI.h"
#include <QMessageBox>
#include "CosGUI.h"
#include "CosCRUDGUI.h";
#include "CosReadOnlyGui.h";

void GUI:: initGUI() {
    QHBoxLayout* lyMain = new QHBoxLayout{};
    setLayout(lyMain); //dau set doar aici pt ca asta vrea sa fie layout-ul principal

    QVBoxLayout* lyStanga = new QVBoxLayout;

    // tabelActivitati = new QTableWidget;
    // tabelActivitati->setColumnCount(4);
    // tabelActivitati->setHorizontalHeaderLabels({"Titlu", "Descriere", "Tip", "Durata"});
    // tabelActivitati->setEditTriggers(QAbstractItemView::NoEditTriggers);
    // tabelActivitati->setSelectionBehavior(QAbstractItemView::SelectRows);
    // tabelActivitati->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    tabelActivitati = new QTableView;
    modelActivitati = new TableModel{this};
    tabelActivitati->setModel(modelActivitati);

    // Setări de aspect pentru selecție și dimensiune
    tabelActivitati->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabelActivitati->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabelActivitati->setSelectionMode(QAbstractItemView::SingleSelection);


    lyStanga->addWidget(tabelActivitati);

    QHBoxLayout* lyFiltrareStanga = new QHBoxLayout;
    btnFiltrareDescriere = new QPushButton("Filtrare Descriere");
    btnFiltrareTip = new QPushButton("Filtrare Tip");
    btnReload = new QPushButton("Reload / Toate");

    lyFiltrareStanga->addWidget(btnFiltrareDescriere);
    lyFiltrareStanga->addWidget(btnFiltrareTip);
    lyFiltrareStanga->addWidget(btnReload);

    lyStanga->addLayout(lyFiltrareStanga);

    lyMain->addLayout(lyStanga);

    QVBoxLayout* lyDreapta = new QVBoxLayout;

    QFormLayout* lyForm = new QFormLayout;
    txtTitlu = new QLineEdit;
    txtDescriere = new QLineEdit;
    txtTip = new QLineEdit;
    txtDurata = new QLineEdit;

    lyForm->addRow("Titlu: ", txtTitlu); //addRow pt perechea
    lyForm->addRow("Descriere: ", txtDescriere);
    lyForm->addRow("Tip: ", txtTip);
    lyForm->addRow("Durata: ", txtDurata);

    //cutia_mare->addlayout(cutia_mica)
    lyDreapta->addLayout(lyForm);

    QHBoxLayout* lyButoane = new QHBoxLayout;
    btnAdauga = new QPushButton("Adauga");
    btnSterge = new QPushButton("Sterge");
    btnModifica = new QPushButton("Modifica");
    btnCauta = new QPushButton("Cauta");
    btnUndo = new QPushButton("Undo");


    lyButoane->addWidget(btnAdauga);
    lyButoane->addWidget(btnSterge);
    lyButoane->addWidget(btnModifica);
    lyButoane->addWidget(btnCauta);
    lyButoane->addWidget(btnUndo);

    lyDreapta->addLayout(lyButoane);

    btnSortareTitlu = new QPushButton("Sorteaza dupa titlu");
    lyDreapta->addWidget(btnSortareTitlu);

    btnSortareDescriere = new QPushButton("Sorteaza dupa descriere");
    lyDreapta->addWidget(btnSortareDescriere);

    btnSortareTipDurata = new QPushButton("Sorteaza dupa tip si durata");
    lyDreapta->addWidget(btnSortareTipDurata);

    btnDeschideCos = new QPushButton("Deschide Cos");
    lyDreapta->addWidget(btnDeschideCos);

    btnAdaugaCos = new QPushButton("Adaugă în Coș");
    btnGolesteCos = new QPushButton("Golește Coșul");
    txtNrGenerareCos = new QLineEdit();
    txtNrGenerareCos->setPlaceholderText("Nr. generare...");
    btnGenerareCos = new QPushButton("Generează Coș");

    btnOpenCosCRUD = new QPushButton("Deschide Fereastră Cos (Tabel)");
    btnOpenCosReadOnly = new QPushButton("Deschide Fereastră Cos (Desen)");


    QFormLayout* lyCos = new QFormLayout;
    lyCos->addRow("Operațiuni Coș:", btnAdaugaCos);
    lyCos->addRow(btnGolesteCos, new QLabel(""));

    QHBoxLayout* lyGen = new QHBoxLayout;
    lyGen->addWidget(txtNrGenerareCos);
    lyGen->addWidget(btnGenerareCos);
    lyCos->addRow("Generare random:", lyGen);

    lyCos->addRow("Ferestre noi:", btnOpenCosCRUD);
    lyCos->addRow("", btnOpenCosReadOnly);


    lyDreapta->addLayout(lyCos);


    lyButoaneDinamice = new QVBoxLayout;
    lyDreapta->addLayout(lyButoaneDinamice);

    lyMain->addLayout(lyDreapta);

}

void GUI::loadData() {
    modelActivitati->setActivitati(srv.get_toate_activitatiile());
}

void GUI::connectSignalsSlots() {
    QObject::connect(btnAdauga, &QPushButton::clicked, this, [this]() {
        std::string titlu = txtTitlu->text().toStdString();
        std::string descriere = txtDescriere->text().toStdString();
        std::string tip = txtTip->text().toStdString();
        int durata = txtDurata->text().toInt();
        try {
            srv.adauga_activitate(titlu, descriere, tip, durata);
            loadData();
            adaugaButoaneDinamice();
            txtTitlu->clear();
            txtDescriere->clear();
            txtTip->clear();
            txtDurata->clear();
        } catch (const std::exception& exe) {
            QMessageBox::warning(this, "Eroare la Adaugare", QString::fromStdString(exe.what()));
        }
    });

    QObject::connect(btnSterge, &QPushButton::clicked, this, [this]() {
        std::string titlu = txtTitlu->text().toStdString();
        try {
            srv.sterge_activitate(titlu);
            loadData();
            adaugaButoaneDinamice();
            txtTitlu->clear();
        } catch (const std::exception& exe) {
            QMessageBox::warning(this, "Eroare la Stergere", QString::fromStdString(exe.what()));
        }
    });

    QObject::connect(btnModifica, &QPushButton::clicked, this, [this]() {
        std::string titlu = txtTitlu->text().toStdString();
        std::string descriereNoua = txtDescriere->text().toStdString();
        std::string tipNou = txtTip->text().toStdString();
        int durataNoua = txtDurata->text().toInt();
        try {
            srv.modificare_activitate(titlu, descriereNoua, tipNou, durataNoua);
            loadData();
            adaugaButoaneDinamice();
            txtTitlu->clear();
            txtDescriere->clear();
            txtTip->clear();
            txtDurata->clear();
        } catch (const std::exception& exe) {
            QMessageBox::warning(this, "Eroare la Modificare", QString::fromStdString(exe.what()));
        }
    });

    QObject::connect(btnCauta, &QPushButton::clicked, this, [this]() {
        std::string titlu = txtTitlu->text().toStdString();
        try {
            auto act = srv.cautare_activitate(titlu);
            txtDescriere->setText(QString::fromStdString(act.get_descriere()));
            txtTip->setText(QString::fromStdString(act.get_tip()));
            txtDurata->setText(QString::number(act.get_durata()));
        } catch (const std::exception& exe) {
            QMessageBox::warning(this, "Eroare la Cautare", QString::fromStdString(exe.what()));
            txtDescriere->clear();
            txtTip->clear();
            txtDurata->clear();
        }
    });

    QObject::connect(btnSortareTitlu, &QPushButton::clicked, this, [this]() {
        modelActivitati->setActivitati(srv.sortare_dupa_titlu());
    });

    QObject::connect(btnSortareDescriere, &QPushButton::clicked, this, [this]() {
        modelActivitati->setActivitati(srv.sortare_dupa_descriere());
    });

    QObject::connect(btnSortareTipDurata, &QPushButton::clicked, this, [this]() {
        modelActivitati->setActivitati(srv.sortare_dupa_tip_durata());
    });

    QObject::connect(btnDeschideCos, &QPushButton::clicked, this, [this]() {
        CosGUI* fereastraCos = new CosGUI(srv);
        fereastraCos->show();
    });

    QObject::connect(btnFiltrareDescriere, &QPushButton::clicked, this, [this]() {
        std::string desc = txtDescriere->text().toStdString();
        if (desc.empty()) {
            QMessageBox::warning(this, "Atenție", "Scrie o descriere în căsuță pentru a filtra!");
            return;
        }
        modelActivitati->setActivitati(srv.filtrare_dupa_descriere(desc));
    });

    QObject::connect(btnFiltrareTip, &QPushButton::clicked, this, [this]() {
        std::string tip = txtTip->text().toStdString();
        if (tip.empty()) {
            QMessageBox::warning(this, "Atenție", "Scrie un tip în căsuță pentru a filtra!");
            return;
        }
        modelActivitati->setActivitati(srv.filtrare_dupa_tip(tip));
    });

    QObject::connect(btnUndo, &QPushButton::clicked, this, [this]() {
        try {
            srv.undo();
            loadData();
        } catch (const std::exception& exe) {
            QMessageBox::warning(this, "Eroare Undo", QString::fromStdString(exe.what()));
        }
    });

    QObject::connect(btnReload, &QPushButton::clicked, this, [this]() {
        loadData();
        txtTitlu->clear();
        txtDescriere->clear();
        txtTip->clear();
        txtDurata->clear();
    });

    QObject::connect(btnAdaugaCos, &QPushButton::clicked, this, [this]() {
        auto sel = tabelActivitati->selectionModel()->selectedIndexes();
        if (sel.isEmpty()) {
            QMessageBox::warning(this, "Atenție", "Selectează o activitate din tabelul principal!");
            return;
        }

        int selRow = sel.at(0).row();
        // Luăm indexul corespunzător rândului selectat și coloanei 0 (Titlu)
        QModelIndex indexTitlu = modelActivitati->index(selRow, 0);
        std::string titlu = modelActivitati->data(indexTitlu, Qt::DisplayRole).toString().toStdString();

        try {
            srv.adauga_in_cos(titlu);
        } catch (const std::exception& ex) {
            QMessageBox::warning(this, "Eroare", ex.what());
        }
    });


    QObject::connect(btnGolesteCos, &QPushButton::clicked, this, [this]() {
        try {
            srv.goleste_cos();
        } catch (const std::exception& ex) {
            QMessageBox::warning(this, "Eroare", ex.what());
        }
    });


    QObject::connect(btnGenerareCos, &QPushButton::clicked, this, [this]() {
        QString text = txtNrGenerareCos->text();
        if (text.isEmpty()) {
            QMessageBox::warning(this, "Atenție", "Introdu un număr pentru a genera!");
            return;
        }

        try {
            srv.genereaza_cos_aleator(text.toInt());
            txtNrGenerareCos->clear();
        } catch (const std::exception& ex) {
            QMessageBox::warning(this, "Eroare", ex.what());
        }
    });


    QObject::connect(btnOpenCosCRUD, &QPushButton::clicked, this, [this]() {
        auto* fereastraCRUD = new CosCRUDGUI(srv);
        fereastraCRUD->show();
    });


    QObject::connect(btnOpenCosReadOnly, &QPushButton::clicked, this, [this]() {
        auto* fereastraDesen = new CosReadOnlyGUI(srv);
        fereastraDesen->show();
    });

}

void GUI::adaugaButoaneDinamice() {
    QLayoutItem* item;
    while ((item = lyButoaneDinamice->takeAt(0)) != nullptr) {
        if (item->widget()) delete item->widget();
        delete item;
    }

    auto raport = srv.raport_tip_activitati();


    for (const auto& pereche : raport) {
        std::string tip = pereche.first;
        int nrActivitati = pereche.second;


        QPushButton* btn = new QPushButton(QString::fromStdString(tip));
        lyButoaneDinamice->addWidget(btn);


        QObject::connect(btn, &QPushButton::clicked, this, [this, tip, nrActivitati]() {

            QString mesaj = "Exista " + QString::number(nrActivitati) + " activitati de tipul " + QString::fromStdString(tip);


            QMessageBox::information(this, "Detalii Tip", mesaj);
        });
    }
}

