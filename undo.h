#pragma once
#include "domain.h"
#include "repository.h"

class ActiuneUndo {
public:
    virtual void doUndo() = 0;
    virtual ~ActiuneUndo() = default;
};

class UndoAdaugare: public ActiuneUndo {
    activitate act_adaugata;
    RepoAbstract& repo;  // <--- Modificat
public:
    // <--- Modificat si in paranteze aici:
    UndoAdaugare(RepoAbstract& r, const activitate& a) : act_adaugata{a}, repo{r} {}

    void doUndo() override {
        repo.remove(act_adaugata.get_titlu());
    }
};

class UndoStergere: public ActiuneUndo {
    activitate act_stearsa;
    RepoAbstract& repo; // <--- Modificat
public:
    // <--- Modificat si in paranteze aici:
    UndoStergere(RepoAbstract& r, const activitate& a) : act_stearsa{a}, repo{r} {}

    void doUndo() override {
        repo.store(act_stearsa);
    }
};

class UndoModificare : public ActiuneUndo {
    activitate act_veche;
    RepoAbstract& repo; // <--- Modificat
public:
    // <--- Modificat si in paranteze aici:
    UndoModificare(RepoAbstract& r, const activitate& a_veche) : act_veche{a_veche}, repo{r} {}

    void doUndo() override {
        repo.update(act_veche);
    }
};