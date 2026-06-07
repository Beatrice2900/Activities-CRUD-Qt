//
// Created by Beatrice on 3/27/26.
//

#include "ui.h"
#include <string>
#include <iostream>
#include <limits>

using std::cout;
using std::cin;
using std::string;


void ui::afiseaza_lista(const vector<activitate>& lista) {
    if (lista.empty()) {
        cout<<"Nu exista activitati de afisat \n";
        return;
    }
    for (const activitate& a : lista) {
        cout << "Titlu: " << a.get_titlu() << " | Descriere: " << a.get_descriere()
             << " | Tip: " << a.get_tip() << " | Durata: " << a.get_durata() << "\n";
    }
}

void ui::afiseaza_meniu() {
    cout<<"\n----MENIU----\n";
    cout<<"1. Adauga activitate \n";
    cout<<"2. Sterge activitate \n";
    cout<<"3. Modifica activitate \n";
    cout<<"4. Afiseaza toate activitatiile \n";
    cout<<"5. Cauta activitate \n";
    cout<<"6. Filtreaza dupa descriere \n";
    cout<<"7. Filtreaza dupa tip \n";
    cout<<"8. Sorteaza dupa titlu \n";
    cout<<"9. Sorteaza dupa descriere \n";
    cout<<"10. Sorteaza dupa tip si durata \n";
    cout<<"---MENIU LISTA CURENTA---\n";
    cout<<"11. Goleste lista \n";
    cout<<"12. Adauga in lista \n";
    cout<<"13. Genereaza lista \n";
    cout<<"14. Export \n";
    cout<<"15. Raporturi \n";
    cout<<"16. Undo \n";
    cout<<"0. Iesire \n";
}

void ui::ui_adauga() {
    string titlu, descriere, tip;
    double durata =0.0;
    cout<<"Titlu: "; cin>>titlu;
    cout<<"Descriere: "; cin>>descriere;
    cout<<"Tip: "; cin>>tip;
    cout<<"Durata: "; cin>>durata;
    try {
        srv.adauga_activitate(titlu, descriere,tip,durata);
        cout<<"Activitatea a fost adaugata cu succes! \n";
    }catch (const valid_exception& ve) {
        cout<<"Eroare validare: \n"<<ve.get_message()<<'\n';
    }catch (const repo_exception& re) {
        cout<<"Eroare repository: \n"<<re.get_message()<<'\n';
    }
}

void ui::ui_sterge() {
    string titlu;
    cout<<"Introduceti titlul activitatii de sters: ";
    cin>>titlu;

    try {
        srv.sterge_activitate(titlu);
        cout<<"Activitatea a fost stearsa cu succes \n";
    }catch (const repo_exception& re) {
        cout<<"Eroare: \n"<<re.get_message()<<'\n';
    }
}

void ui::ui_modifica() {
    string titlu, desc_noua,tip_nou;
    double durata_noua=0.0;
    cout << "Titlul activitatii pe care vreti sa o modificati: "; cin >> titlu;
    cout << "Descriere noua: "; cin >> desc_noua;
    cout << "Tip nou: "; cin >> tip_nou;
    cout << "Durata noua: "; cin >> durata_noua;

    try {
        srv.modificare_activitate(titlu, desc_noua, tip_nou,durata_noua);
        cout<<"Activitatea modificata cu succes \n";
    }catch (const valid_exception& ve) {
        cout<<"Eroare: \n"<<ve.get_message()<<"\n";
    }catch (const repo_exception& re) {
        cout<<"Eroare: \n"<<re.get_message()<<"\n";
    }
}

void ui::ui_afiseaza_toate() {
    try {
        afiseaza_lista(srv.get_toate_activitatiile());
    } catch (const repo_exception& re) {
        cout << "Eroare Repo: " << re.get_message() << "\n";
    }
}

void ui::ui_cauta() {
    string titlu;
    cout<<"Introduceti titlul activitatii cautate: "; cin>>titlu;
    try {
        const activitate& a=srv.cautare_activitate(titlu);
        cout<<"Titlu: "<<a.get_titlu()<<" Descriere: "<<a.get_descriere()
        <<" Tip: "<<a.get_tip()<<" Durata: "<<a.get_durata()<<"\n";
    }catch (const repo_exception& re) {
        cout<<"Eroare: \n"<<re.get_message()<<"\n";
    }
}

void ui::ui_filtreaza_descriere() {
    string desc;
    cout << "Introduceti descrierea pentru filtrare: "; cin >> desc;
    try {
        afiseaza_lista(srv.filtrare_dupa_descriere(desc));
    } catch (const repo_exception& re) {
        cout << "Eroare Repo: " << re.get_message() << "\n";
    }
}

void ui::ui_filtreaza_tip() {
    string tip;
    cout << "Introduceti tipul pentru filtrare: "; cin >> tip;
    try {
        afiseaza_lista(srv.filtrare_dupa_tip(tip));
    } catch (const repo_exception& re) {
        cout << "Eroare Repo: " << re.get_message() << "\n";
    }
}

void ui::ui_sorteaza_titlu() {
    try {
        afiseaza_lista(srv.sortare_dupa_titlu());
    } catch (const repo_exception& re) {
        cout << "Eroare Repo: " << re.get_message() << "\n";
    }
}

void ui::ui_sorteaza_descriere() {
    try {
        afiseaza_lista(srv.sortare_dupa_descriere());
    } catch (const repo_exception& re) {
        cout << "Eroare Repo: " << re.get_message() << "\n";
    }
}

void ui::ui_sorteaza_tip_durata() {
    try {
        afiseaza_lista(srv.sortare_dupa_tip_durata());
    } catch (const repo_exception& re) {
        cout << "Eroare Repo: " << re.get_message() << "\n";
    }
}

void ui::ui_goleste_cos() {
    srv.goleste_cos();
    cout<<"Lista curenta a fost golita \n";
    cout<<"Numarul total de activitati in lista curenta: "<<srv.get_cos_curent().size()<<" \n";
}

void ui::ui_adauga_cos() {
    string titlu;
    cout<<"Introduceti titlul activitatii de adaugat in lista: ";
    cin>>titlu;
    try {
        srv.adauga_in_cos(titlu);
        cout<<"Activitatea a fost adaugata cu succes \n";
    } catch (const repo_exception& re) {
        cout << "Eroare: " << re.get_message() << "\n";
    }
    cout<<"Numarul total de activitati in lista curenta: "<<srv.get_cos_curent().size()<<" \n";
}

void ui::ui_genereaza_cos() {
    int numar=0;
    cout<<"Introduceti cate activitati doriti sa generati: ";
    cin>>numar;
    try {
        srv.genereaza_cos_aleator(numar);
        cout<<"Activitati generate cu succes \n";
    } catch (const valid_exception& ve) {
        cout<<"Eroare: "<< ve.get_message()<< " \n";
    } catch (const repo_exception& re) {
        cout << "Eroare Repo: " << re.get_message() << "\n";
    }
    cout<<"Numarul total de activitati in lista curenta: "<<srv.get_cos_curent().size()<<" \n";
}

void ui::ui_exporta_cos() {
    int format;
    cout<<"Alegeti formatul pentru export \n";
    cout<<"1. Export in format HTML \n";
    cout<<"2. Export in format CSV \n";
    cout<<"Optiunea ta: ";
    cin>>format;
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    string nume_fisier;

    cout<<"Introduceti numele fisierului ( .html sau .csv ): ";
    getline(cin, nume_fisier);

    try {
        if (format == 1){
            srv.exporta_cos_html(nume_fisier);
            cout << "Lista exportata cu succes in fisierul " << nume_fisier << "!\n";
        }else if (format == 2 ) {
            srv.exporta_cos_csv(nume_fisier);
            cout << "Lista exportata cu succes in fisierul " << nume_fisier << "!\n";
        }else {
            cout<<"Eroare, trebuie sa alegi 1 sau 2 \n";
        }
    } catch (const valid_exception& ve) {
        cout<<"Eroare: "<< ve.get_message()<< " \n";
    }
    cout<<"Numarul total de activitati in lista curenta: "<<srv.get_cos_curent().size()<<" \n";
}

void ui::ui_raport_tipuri() {
    try {
        auto raport = srv.raport_tip_activitati();

        if (raport.empty()) {
            cout << "Nu exista activitati in baza de date pentru a genera raportul!\n";
            return;
        }

        cout << "\n--- RAPORT: Numar activitati pe tipuri ---\n";
        for (const auto& pereche : raport) {
            cout << "Tipul '" << pereche.first << "': " << pereche.second << " activitati\n";
        }
        cout << "------------------------------------------\n";
    } catch (const repo_exception& re) {
        cout << "Eroare Repo: " << re.get_message() << "\n";
    }
}

void ui::ui_undo() {
    try {
        srv.undo();
        cout<<"Undo a fost realizat cu succes! \n";
    }catch (const valid_exception& ve) {
        cout<<"Eroare Validare: "<<ve.get_message()<<"\n";
    }catch (const repo_exception& re) {
        cout<<"Eroare Repo: "<<re.get_message()<<"\n";
    }
}

void ui::run() {
    int cmd = 0;
    bool ruleaza = true;

    constexpr int CMD_IESIRE = 0;
    constexpr int CMD_ADAUGA = 1;
    constexpr int CMD_STERGE = 2;
    constexpr int CMD_MODIFICA = 3;
    constexpr int CMD_AFISEAZA_TOATE = 4;
    constexpr int CMD_CAUTA = 5;
    constexpr int CMD_FILTREAZA_DESCRIERE = 6;
    constexpr int CMD_FILTREAZA_TIP = 7;
    constexpr int CMD_SORTEAZA_TITLU = 8;
    constexpr int CMD_SORTEAZA_DESCRIERE = 9;
    constexpr int CMD_SORTEAZA_TIP_DURATA = 10;
    constexpr int CMD_GOLESTE_COS = 11;
    constexpr int CMD_ADAUGA_COS = 12;
    constexpr int CMD_GENEREAZA_COS = 13;
    constexpr int CMD_EXPORTA_COS = 14;
    constexpr int CMD_RAPORT = 15;
    constexpr int CMD_UNDO = 16;

    while (ruleaza) {
        afiseaza_meniu();
        cout << ">>> Introduceti comanda: ";
        cin >> cmd;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "-> EROARE: Va rugam sa introduceti un numar!\n";
            continue;
        }

        switch (cmd) {
            case CMD_ADAUGA: ui_adauga(); break;
            case CMD_STERGE: ui_sterge(); break;
            case CMD_MODIFICA: ui_modifica(); break;
            case CMD_AFISEAZA_TOATE: ui_afiseaza_toate(); break;
            case CMD_CAUTA: ui_cauta(); break;
            case CMD_FILTREAZA_DESCRIERE: ui_filtreaza_descriere(); break;
            case CMD_FILTREAZA_TIP: ui_filtreaza_tip(); break;
            case CMD_SORTEAZA_TITLU: ui_sorteaza_titlu(); break;
            case CMD_SORTEAZA_DESCRIERE: ui_sorteaza_descriere(); break;
            case CMD_SORTEAZA_TIP_DURATA: ui_sorteaza_tip_durata(); break;
            case CMD_GOLESTE_COS: ui_goleste_cos(); break;
            case CMD_ADAUGA_COS: ui_adauga_cos(); break;
            case CMD_GENEREAZA_COS: ui_genereaza_cos(); break;
            case CMD_EXPORTA_COS: ui_exporta_cos(); break;
            case CMD_RAPORT: ui_raport_tipuri(); break;
            case CMD_UNDO: ui_undo(); break;

            case CMD_IESIRE:
                cout << "La revedere!\n";
                ruleaza = false;
                break;
            default:
                cout << "-> Comanda invalida!\n";
                break;
        }
    }
}