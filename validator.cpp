//
// Created by Beatrice on 3/27/26.
//

#include "validator.h"

void validator::valideaza(const activitate& a) const{
    string erori;
    if (a.get_titlu().empty()) {
        erori+="Titlul nu poate fi vid \n";
    }
    if (a.get_descriere().empty()) {
        erori+="Descrierea nu poate fi vida \n";
    }
    if (a.get_tip().empty()) {
        erori+="Tipul nu poate fi vid \n";
    }
    if (a.get_durata()<0) {
        erori+="Durata nu poate fi mai mica decat 0 \n";
    }
    if (!erori.empty()) {
        throw valid_exception(erori);
    }
}