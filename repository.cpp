//
// Created by Beatrice on 3/27/26.
//

#include "repository.h"
#include <algorithm>


void repository::store(const activitate& activ) {
    auto it= std::find_if(activitati.begin(), activitati.end(),[&activ](const activitate& a) {
        return a.get_titlu()==activ.get_titlu() && a.get_descriere()==activ.get_descriere();
    });

    if (it !=activitati.end()) {
        throw repo_exception("Activitatea exista deja");
    }
    activitati.push_back(activ);
}

void repository::remove(const string& titlu) {
    auto it=std::find_if(activitati.begin(), activitati.end(),[&titlu](const activitate& a) {
       return a.get_titlu()==titlu;
    });
    if (it == activitati.end()) {
        throw repo_exception("Activitatea nu exista");
    }
    activitati.erase(it);
}

void repository::update(const activitate& activitate_noua) {
    auto it=std::find_if(activitati.begin(), activitati.end(),[&activitate_noua](const activitate& a) {
       return a.get_titlu()==activitate_noua.get_titlu();
    });
    if (it == activitati.end()) {
        throw repo_exception("Activitatea pe care incerci sa o modifici nu exista");
    }
    *it=activitate_noua;
}

const activitate& repository::find(const string& titlu) {
    auto it=std::find_if(activitati.begin(), activitati.end(), [&titlu](const activitate& a) {
       return a.get_titlu()==titlu;
    });
    if (it ==activitati.end()) {
        throw repo_exception("Activitatea cautata nu a fost gasita");
    }
    return *it;
}

const vector<activitate>& repository::get_all() const{
    return activitati;
}


void RepoDictionar::arunca_exceptie_probabilitate() const {
    std::mt19937 mt{std::random_device{}()};
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    
    if (dist(mt) < probabilitate) {
        throw repo_exception("Exceptie probabilitate: Ghinion! Actiunea nu a putut fi executata.");
    }
}

void RepoDictionar::store(const activitate& a) {
    arunca_exceptie_probabilitate();
    if (activitati.find(a.get_titlu()) != activitati.end()) {
        throw repo_exception("Activitatea exista deja");
    }
    activitati.insert({a.get_titlu(), a});
}

void RepoDictionar::remove(const string& titlu) {
    arunca_exceptie_probabilitate();
    if (activitati.find(titlu) == activitati.end()) {
        throw repo_exception("Activitatea nu exista");
    }
    activitati.erase(titlu);
}

void RepoDictionar::update(const activitate& activitate_noua) {
    arunca_exceptie_probabilitate();

    auto it = activitati.find(activitate_noua.get_titlu());

    if (it == activitati.end()) {
        throw repo_exception("Activitatea pe care incerci sa o modifici nu exista");
    }

    it->second = activitate_noua;
}

const activitate& RepoDictionar::find(const string& titlu) {
    arunca_exceptie_probabilitate();
    auto it = activitati.find(titlu);
    if (it == activitati.end()) {
        throw repo_exception("Activitatea cautata nu a fost gasita");
    }
    return it->second;
}

const vector<activitate>& RepoDictionar::get_all() const {
    arunca_exceptie_probabilitate();

    cache.clear();
    for (const auto& pereche : activitati) {
        cache.push_back(pereche.second);
    }
    return cache;
}