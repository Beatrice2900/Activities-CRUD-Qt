#include "CosGUI.h"
#include <QMessageBox>

CosGUI::CosGUI(service& srv) : srv{srv} {
    initGUI();
    connectSignalsSlots();
    srv.addObserver(this);
    loadData();
}

void CosGUI::initGUI() {
    QVBoxLayout* lyMain = new QVBoxLayout;
    this->setLayout(lyMain);

    listaCos = new QListWidget;
    lyMain->addWidget(listaCos);

    QFormLayout* lyForm = new QFormLayout;
    txtTitlu = new QLineEdit;
    lyForm->addRow("Titlu activitate:", txtTitlu);
    lyMain->addLayout(lyForm);

    QHBoxLayout* lyButoane1 = new QHBoxLayout;
    btnAdaugaCos = new QPushButton("Adauga in Cos: ");
    btnGolesteCos = new QPushButton("Goleste Cos: ");
    lyButoane1->addWidget(btnAdaugaCos);
    lyButoane1->addWidget(btnGolesteCos);
    lyMain->addLayout(lyButoane1);

    QFormLayout* lyFormActiuni = new QFormLayout;

    txtNumarGenereaza = new QLineEdit;
    btnGenereazaCos = new QPushButton("Genereaza cos: ");


    QHBoxLayout* lyGenereaza = new QHBoxLayout;
    lyGenereaza->addWidget(txtNumarGenereaza);
    lyGenereaza->addWidget(btnGenereazaCos);
    lyFormActiuni->addRow("Nr activitati: ", lyGenereaza);

    txtNumeExport = new QLineEdit;
    btnExportaCos = new QPushButton("Exporta cos: ");

    QHBoxLayout* lyExport = new QHBoxLayout;
    lyExport->addWidget(txtNumeExport);
    lyExport->addWidget(btnExportaCos);
    lyFormActiuni->addRow("Nume fisier (.csv/.html):", lyExport);

    lyMain->addLayout(lyFormActiuni);

}

void CosGUI::loadData() {
    listaCos->clear();

    for (const auto& act : srv.get_cos_curent()) {
        QString titlu = QString::fromStdString(act.get_titlu());
        QString descriere = QString::fromStdString(act.get_descriere());
        QString tip = QString::fromStdString(act.get_tip());
        QString durata = QString::number(act.get_durata());

        QString randDeAfisat = titlu + " | Desc: " + descriere + " | Tip: " + tip + " | Durata: " + durata + " min";
        listaCos->addItem(randDeAfisat);
    }
}

void CosGUI::connectSignalsSlots() {
    QObject::connect(btnAdaugaCos, &QPushButton::clicked, this, [this]() {
        std::string titlu = txtTitlu->text().toStdString();
        try {
            srv.adauga_in_cos(titlu);
            loadData();
            txtTitlu->clear();
        }catch (const std::exception& ex) {
            QMessageBox::warning(this, "Eroare", QString::fromStdString(ex.what()));
        }
    });

    QObject::connect(btnGolesteCos, &QPushButton::clicked, this, [this]() {
        srv.goleste_cos();
        //loadData();
    });
    QObject::connect(btnGenereazaCos, &QPushButton::clicked, this, [this]() {
        QString txtNumar = txtNumarGenereaza->text();

        if (txtNumar.isEmpty()) {
            //QMessageBox::warning(parinte, "Titlul Ferestrei", "Mesajul explicativ");
            QMessageBox::warning(this, "Atentie", "introdu un nr de activitati pe care vrei sa le generezi");
            return;
        }
        int numar = txtNumar.toInt();
        try {
            srv.genereaza_cos_aleator(numar);
            //loadData();
            txtNumarGenereaza->clear();
        }catch (const std::exception& ex) {
            QMessageBox::warning(this, "Eroare", QString::fromStdString(ex.what()));
        }
    });

    QObject::connect(btnExportaCos, &QPushButton::clicked, this, [this]() {

        QString numeFisier =  txtNumeExport->text();
        // QMessageBox::information(this, "Test", "Nume fisier: '" + numeFisier + "'");
        // QMessageBox::information(this, "Test", "ends with html: " + QString::number(numeFisier.endsWith(".html")));
        if (numeFisier.isEmpty()) {
            QMessageBox::warning(this, "Atentie", "Trebuie sa introduci numele fiiserului! ");
            return;
        }
        std::string nume = numeFisier.toStdString();
        try {
            if (numeFisier.endsWith(".html")) {
                srv.exporta_cos_html(nume);
                QMessageBox::information(this, "Test", "Export reusit!");
                loadData();
                txtNumeExport->clear();
            }
            else if (numeFisier.endsWith(".csv")) {
                srv.exporta_cos_csv(nume);
                QMessageBox::information(this, "Test", "Export reusit!");
                loadData();
                txtNumeExport->clear();
            }
            else {
                QMessageBox::warning(this,"Eroare extensie", "te rog sa adaugi extensia .html sau .csv");
            }
        }catch (const std::exception& ex) {
                QMessageBox::warning(this, "Eroare la export", QString::fromStdString(ex.what()));
        }
    });
}

void CosGUI::update() {
    loadData();
}

CosGUI::~CosGUI() {
    srv.removeObserver(this);
}