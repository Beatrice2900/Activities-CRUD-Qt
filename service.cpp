//
// Created by Beatrice on 3/27/26.
//
#include "service.h"
#include <algorithm>
#include <iterator>
#include <random>
#include <fstream>


void service::adauga_activitate(const string& titlu,const string& descriere,const string& tip, double durata) {

    activitate activitate_noua{titlu, descriere,tip,durata};
    val.valideaza(activitate_noua);
    repo.store(activitate_noua);

    UndoActions.push_back(std::make_unique<UndoAdaugare>(repo, activitate_noua));
}

void service::sterge_activitate(const string& titlu) {
    activitate act_de_sters=repo.find(titlu);

    repo.remove(titlu);

    UndoActions.push_back(std::make_unique<UndoStergere>(repo, act_de_sters));


}

void service::modificare_activitate(const string& titlu,const string& descriere_noua,const string& tip_nou, double durata_noua) {
    activitate act_veche=repo.find(titlu);

    activitate activitate_actualizata{titlu, descriere_noua,tip_nou, durata_noua};
    val.valideaza(activitate_actualizata);
    repo.update(activitate_actualizata);

    UndoActions.push_back(std::make_unique<UndoModificare>(repo, act_veche));
}

const activitate& service::cautare_activitate(const string& titlu) const{
    return repo.find(titlu);
}


vector<activitate> service::filtrare_dupa_descriere(const string& descriere) const{
    vector<activitate> rezultat;
    const vector<activitate>& toate=repo.get_all();

    std:: copy_if(toate.begin(), toate.end(), std::back_inserter(rezultat),[&descriere](const activitate& a) {
        return a.get_descriere()==descriere;
    });
    return rezultat;
}

vector<activitate> service::filtrare_dupa_tip(const string& tip)const {
    vector<activitate> rezultat;
    const vector<activitate>& toate=repo.get_all();

    std:: copy_if(toate.begin(), toate.end(), std::back_inserter(rezultat), [&tip](const activitate& a) {
       return a.get_tip()==tip;
    });
    return rezultat;
}

vector<activitate> service::sortare_dupa_titlu() const {
    vector<activitate> copie=repo.get_all();

    std :: sort(copie.begin(), copie.end(), [](const activitate& a1, const activitate& a2) {
       return a1.get_titlu() < a2.get_titlu();
    });
    return copie;
}

vector<activitate> service::sortare_dupa_descriere() const {
    vector<activitate> copie=repo.get_all();

    std :: sort(copie.begin(), copie.end(), [](const activitate& a1, const activitate& a2) {
       return a1.get_descriere() < a2.get_descriere();
    });
    return copie;
}

vector<activitate> service::sortare_dupa_tip_durata() const {
    vector<activitate> copie = repo.get_all();

    std :: sort(copie.begin(), copie.end(), []( const activitate& a1, const activitate& a2) {
       if (a1.get_tip()== a2.get_tip()) {
           return a1.get_durata() < a2.get_durata();
       }
        return a1.get_tip() < a2.get_tip();
    });
    return copie;
}

const vector<activitate>& service::get_toate_activitatiile() const {
    return repo.get_all();
}




void service::goleste_cos() {
    cos_curent.clear();
    this->notify();
}

void service:: adauga_in_cos(const std::string& titlu) {
    const activitate& act=repo.find(titlu);
    cos_curent.push_back(act);
    this->notify();
}

void service:: genereaza_cos_aleator(int numar) {
    vector <activitate> toate=repo.get_all();
    if (toate.empty()) {
        throw valid_exception("Nu exista activitati in baza de date pentru a genera un cos!");
    }
    std::mt19937 mt{ std::random_device{}() };
    std::uniform_int_distribution<> dist(0, static_cast<int>(toate.size() - 1));

    for (int i=0;i<numar;i++) {
        int index_aleator = dist(mt);
        cos_curent.push_back(toate.at(index_aleator));
    }
    this->notify();
}

void service:: exporta_cos_html(const string& nume_fisier) {
    std :: ofstream out(nume_fisier);

    if (! out.is_open()) {
        throw valid_exception("Eroare la deschiderea fisierului " + nume_fisier);
    }

    out<<"<!DOCTYPE html>\n";
    out<<"<html>\n";
    out<<"<head><title>Planificare activitati</title></head> \n";
    out<<"<body style=\"font-family:Arial, sans-serif, margin: 20px\">\n";
    out << "    <h2 style=\"color: #2c3e50;\">Lista mea curenta de activitati</h2>\n";
    out << "    <table border=\"1\" style=\"border-collapse: collapse; width: 100%;\">\n";
    out << "        <tr style=\"background-color: #f2f2f2;\">\n";
    out << "            <th>Titlu</th>\n";
    out << "            <th>Descriere</th>\n";
    out << "            <th>Tip</th>\n";
    out << "            <th>Durata</th>\n";
    out << "        </tr>\n";

    for (const auto& act: cos_curent) {
        out << "        <tr>\n";
        out << "            <td style=\"padding: 8px;\">" << act.get_titlu() << "</td>\n";
        out << "            <td style=\"padding: 8px;\">" << act.get_descriere() << "</td>\n";
        out << "            <td style=\"padding: 8px;\">" << act.get_tip() << "</td>\n";
        out << "            <td style=\"padding: 8px;\">" << act.get_durata() << "</td>\n";
        out << "        </tr>\n";
    }
    out << "    </table>\n";
    out << "</body>\n";
    out << "</html>\n";

    out.close();
    this->notify();
}

void service:: exporta_cos_csv(const string& nume_fisier) {
    std::ofstream out(nume_fisier);

    if (! out.is_open()) {
        throw valid_exception("Eroare la deschidere fisier " + nume_fisier);
    }

    out<<"Titlu,descriere,tip,durata \n";

    for (const auto& act : cos_curent) {
        out<< act.get_titlu()<<" , "<<act.get_descriere()<<" , "<<act.get_tip()<<" , "<<act.get_durata()<<" \n ";
    }
    this->notify();
}

const vector<activitate>& service::get_cos_curent() const{
    return cos_curent;
}

std::unordered_map<string, int> service::raport_tip_activitati() const {
    std::unordered_map<string, int> raport;
    for (const auto& act : repo.get_all()) {
        raport[act.get_tip()]++;
    }
    return raport;
}

void service::undo() {
    if (UndoActions.empty()) {
        throw valid_exception("Nu exista operatii pentru a fac undo !");
    }

    UndoActions.back()->doUndo();
    UndoActions.pop_back();
}