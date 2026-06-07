//
// Created by Beatrice on 3/27/26.
//

#ifndef LAB6_SERVICE_H
#define LAB6_SERVICE_H

#include <string>
#include "domain.h"
#include "repository.h"
#include "validator.h"
#include "Observer.h"
#include "undo.h"
#include <unordered_map>
#include <vector>
#include <memory>
class service: public Observable {

private:
    RepoAbstract& repo;
    validator& val;
    vector<activitate>cos_curent;

    std::vector<std::unique_ptr<ActiuneUndo>> UndoActions;
public:
    service(RepoAbstract& repo, validator& val) :repo{repo}, val{val} {
    }

    //service(const service& ot) = delete;

    void adauga_activitate(const string& titlu,const string& descriere,const string& tip, double durata);

    void sterge_activitate(const string& titlu);

    void modificare_activitate(const string& titlu,const string& descriere_noua,const string& tip_nou, double durata_noua);

    const activitate& cautare_activitate(const string& titlu) const;

    vector<activitate> filtrare_dupa_descriere(const string& descriere) const;

    vector<activitate> filtrare_dupa_tip(const string& tip) const;

    vector<activitate> sortare_dupa_titlu() const;

    vector<activitate> sortare_dupa_descriere() const;

    vector<activitate> sortare_dupa_tip_durata() const;

    const vector<activitate>& get_toate_activitatiile() const;

    void goleste_cos();

    void adauga_in_cos( const std::string& titlu);

    void genereaza_cos_aleator(int numar);

    void exporta_cos_html(const string& nume_fisier);

    void exporta_cos_csv(const string& nume_fisier);

    const vector<activitate>& get_cos_curent() const;

    std::unordered_map<string, int> raport_tip_activitati() const;

    void undo();

    service(const service& ot) = delete;
    service& operator=(const service& ot) = delete;
    service(service&& ot) = delete;
    service& operator=(service&& ot) = delete;
    ~service() = default;
};


#endif //LAB6_SERVICE_H