//
// Created by Beatrice on 3/27/26.
//

#ifndef LAB6_UI_H
#define LAB6_UI_H

#include "service.h"
class ui {
private:
    service& srv;
    void afiseaza_meniu();
    void afiseaza_lista(const vector<activitate>& lista);

    void ui_adauga();
    void ui_sterge();
    void ui_modifica();
    void ui_afiseaza_toate();
    void ui_cauta();

    void ui_filtreaza_descriere();
    void ui_filtreaza_tip();

    void ui_sorteaza_titlu();
    void ui_sorteaza_descriere();
    void ui_sorteaza_tip_durata();

    void ui_goleste_cos();
    void ui_adauga_cos();
    void ui_genereaza_cos();
    void ui_exporta_cos();

    void ui_raport_tipuri();

    void ui_undo();

public:
    explicit ui(service& srv):srv{srv}{}
    ui(const ui& ot) = delete;
    ui& operator=(const ui& ot) = delete;
    ui(ui&& ot) = delete;
    ui& operator=(ui&& ot) = delete;
    ~ui() = default;
    void run();
};


#endif //LAB6_UI_H