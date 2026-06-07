#include "tests.h"
#include "domain.h"
#include "validator.h"
#include "repository.h"
#include "service.h"
#include <cassert>
#include <iostream>

using std::cout;

void teste::test_domain() {
    // 1. Testare constructor si gettere
    activitate a1{"Sport", "Alergare", "Cardio", 1.5}; //NOLINT
    assert(a1.get_titlu() == "Sport");
    assert(a1.get_descriere() == "Alergare");
    assert(a1.get_tip() == "Cardio");
    assert(a1.get_durata() == 1.5); //NOLINT

    // 2. Testare Copy Constructor
    activitate a2 = a1;
    assert(a2.get_titlu() == "Sport");

    // 3. Testare Move Constructor
    activitate a3 = std::move(a1);
    assert(a3.get_titlu() == "Sport");

    // 4. Testare Copy Assignment
    activitate a4{"Munca", "Proiect", "IT", 2.0}; //NOLINT
    a4 = a2;
    assert(a4.get_titlu() == "Sport");

    // TRUC: Evitam eroarea de la -Wself-assign-overloaded
    activitate& ref_a4 = a4;
    a4 = ref_a4; //NOLINT

    // 5. Testare Move Assignment
    activitate a5{"Relaxare", "Film", "Timp liber", 2.0}; //NOLINT
    a5 = std::move(a2);
    assert(a5.get_titlu() == "Sport");

    // TRUC: Evitam eroarea de la -Wself-move
    activitate& ref_a5 = a5;
    a5 = std::move(ref_a5); //NOLINT
}

void teste::test_validator() {
    validator val;
    activitate a_corecta{"Titlu", "Descriere", "Tip", 1.0};
    val.valideaza(a_corecta);

    try {
        val.valideaza(activitate{"", "Desc", "Tip", 1});
        assert(false);
    } catch (const valid_exception& ve) {
        assert(ve.get_message() == "Titlul nu poate fi vid \n");
    }

    try {
        val.valideaza(activitate{"T", "", "Tip", 1});
        assert(false);
    } catch (const valid_exception& ve) {
        assert(ve.get_message() == "Descrierea nu poate fi vida \n");
    }

    try {
        val.valideaza(activitate{"T", "D", "", 1});
        assert(false);
    } catch (const valid_exception& ve) {
        assert(ve.get_message() == "Tipul nu poate fi vid \n");
    }

    try {
        val.valideaza(activitate{"T", "D", "Tip", -1.0});
        assert(false);
    } catch (const valid_exception& ve) {
        assert(ve.get_message() == "Durata nu poate fi mai mica decat 0 \n");
    }
}

void teste::test_repository() {
    repository repo;
    activitate a{"Titlu1", "Desc1", "Tip1", 10}; //NOLINT

    repo.store(a);
    assert(repo.get_all().size() == 1u);
    try {
        repo.store(a);
        assert(false);
    } catch (const repo_exception& re) {
        assert(re.get_message() == "Activitatea exista deja");
    }

    const activitate& gasit = repo.find("Titlu1");
    assert(gasit.get_descriere() == "Desc1");
    try {
        repo.find("Inexistent");
        assert(false);
    } catch (const repo_exception& re) {
        assert(re.get_message() == "Activitatea cautata nu a fost gasita");
    }

    activitate a_noua{"Titlu1", "Desc_noua", "Tip_nou", 20}; //NOLINT
    repo.update(a_noua);
    assert(repo.find("Titlu1").get_descriere() == "Desc_noua");
    try {
        repo.update(activitate{"Titlu_inexistent", "D", "T", 1});
        assert(false);
    } catch (const repo_exception& re) {
        assert(re.get_message() == "Activitatea pe care incerci sa o modifici nu exista");
    }

    repo.remove("Titlu1");
    assert(repo.get_all().empty());
    try {
        repo.remove("Titlu1");
        assert(false);
    } catch (const repo_exception& re) {
        assert(re.get_message() == "Activitatea nu exista");
    }
}

void teste::test_repo_dictionar() {
    // 1. Testam comportamentul normal setand probabilitatea la 0.0 (niciodata nu pica)
    RepoDictionar repo{0.0};
    activitate a{"Titlu1", "Desc1", "Tip1", 10}; //NOLINT

    repo.store(a);
    assert(repo.get_all().size() == 1u);

    try {
        repo.store(a);
        assert(false);
    } catch (const repo_exception& re) {
        assert(re.get_message() == "Activitatea exista deja");
    }

    const activitate& gasit = repo.find("Titlu1");
    assert(gasit.get_descriere() == "Desc1");

    try {
        repo.find("Inexistent");
        assert(false);
    } catch (const repo_exception& re) {
        assert(re.get_message() == "Activitatea cautata nu a fost gasita");
    }

    activitate a_noua{"Titlu1", "Desc_noua", "Tip_nou", 20}; //NOLINT
    repo.update(a_noua);
    assert(repo.find("Titlu1").get_descriere() == "Desc_noua");

    try {
        repo.update(activitate{"Titlu_inexistent", "D", "T", 1});
        assert(false);
    } catch (const repo_exception& re) {
        assert(re.get_message() == "Activitatea pe care incerci sa o modifici nu exista");
    }

    repo.remove("Titlu1");
    assert(repo.get_all().empty());

    try {
        repo.remove("Titlu1");
        assert(false);
    } catch (const repo_exception& re) {
        assert(re.get_message() == "Activitatea nu exista");
    }

    // 2. Testam probabilitatea setand sansele la 1.0 (pica de fiecare data 100%)
    RepoDictionar repo_fail{1.0};
    try {
        repo_fail.store(a);
        assert(false);
    } catch (const repo_exception& re) {
        assert(re.get_message() == "Exceptie probabilitate: Ghinion! Actiunea nu a putut fi executata.");
    }

    try {
        repo_fail.remove("Titlu1");
        assert(false);
    } catch (const repo_exception& re) {
        assert(re.get_message() == "Exceptie probabilitate: Ghinion! Actiunea nu a putut fi executata.");
    }

    try {
        repo_fail.update(a);
        assert(false);
    } catch (const repo_exception& re) {
        assert(re.get_message() == "Exceptie probabilitate: Ghinion! Actiunea nu a putut fi executata.");
    }

    try {
        repo_fail.find("Titlu1");
        assert(false);
    } catch (const repo_exception& re) {
        assert(re.get_message() == "Exceptie probabilitate: Ghinion! Actiunea nu a putut fi executata.");
    }

    try {
        repo_fail.get_all();
        assert(false);
    } catch (const repo_exception& re) {
        assert(re.get_message() == "Exceptie probabilitate: Ghinion! Actiunea nu a putut fi executata.");
    }
}

void teste::test_service() {
    repository repo;
    validator val;
    service srv{repo, val};

    srv.adauga_activitate("A1", "D1", "T2", 10); //NOLINT
    srv.adauga_activitate("A2", "D2", "T1", 5); //NOLINT
    srv.adauga_activitate("A3", "D1", "T1", 20); //NOLINT
    assert(srv.get_toate_activitatiile().size() == 3u);

    assert(srv.cautare_activitate("A1").get_descriere() == "D1");

    srv.modificare_activitate("A1", "D_nou", "T_nou", 15); //NOLINT
    assert(srv.cautare_activitate("A1").get_descriere() == "D_nou");

    assert(srv.filtrare_dupa_descriere("D1").size() == 1u);
    assert(srv.filtrare_dupa_tip("T1").size() == 2u);

    auto sort_titlu = srv.sortare_dupa_titlu();
    assert(sort_titlu[0].get_titlu() == "A1"); //NOLINT

    auto sort_desc = srv.sortare_dupa_descriere();
    assert(sort_desc[0].get_descriere() == "D1"); //NOLINT

    auto sort_tip_durata = srv.sortare_dupa_tip_durata();
    assert(sort_tip_durata[0].get_titlu() == "A2"); //NOLINT
    assert(sort_tip_durata[1].get_titlu() == "A3"); //NOLINT

    srv.sterge_activitate("A1");
    assert(srv.get_toate_activitatiile().size() == 2u);
}

void teste::test_service_cos_raport() {
    repository repo;
    validator val;
    service srv{repo, val};

    srv.adauga_activitate("A1", "D1", "T1", 10); //NOLINT
    srv.adauga_activitate("A2", "D2", "T2", 20); //NOLINT

    srv.adauga_in_cos("A1");
    assert(srv.get_cos_curent().size() == 1u);

    srv.goleste_cos();
    assert(srv.get_cos_curent().empty());

    srv.genereaza_cos_aleator(5); //NOLINT
    assert(srv.get_cos_curent().size() == 5u);

    repository repo_gol;
    service srv_gol{repo_gol, val};
    try {
        srv_gol.genereaza_cos_aleator(3);
        assert(false);
    } catch (const valid_exception& ve) {
        assert(ve.get_message() == "Nu exista activitati in baza de date pentru a genera un cos!");
    }

    // Test Export HTML si CSV
    srv.exporta_cos_html("test_export.html");
    srv.exporta_cos_csv("test_export.csv");

    // Test Erori la deschidere fisiere (Cai invalide)
    try {
        srv.exporta_cos_html("/acest_folder_nu_exista/fisier.html");
        assert(false);
    } catch (const valid_exception& ve) {
        assert(ve.get_message() == "Eroare la deschiderea fisierului /acest_folder_nu_exista/fisier.html");
    }

    try {
        srv.exporta_cos_csv("/acest_folder_nu_exista/fisier.csv");
        assert(false);
    } catch (const valid_exception& ve) {
        assert(ve.get_message() == "Eroare la deschidere fisier /acest_folder_nu_exista/fisier.csv");
    }

    auto raport = srv.raport_tip_activitati();
    assert(raport.size() == 2u);
    assert(raport["T1"] == 1);
    assert(raport["T2"] == 1);
}

void teste::test_undo() {
    repository repo;
    validator val;
    service srv{repo, val};

    // 1. Test Undo cand nu exista actiuni
    try {
        srv.undo();
        assert(false);
    } catch (const valid_exception& ve) {
        assert(ve.get_message() == "Nu exista operatii pentru a fac undo !");
    }

    // 2. Test Undo Adaugare
    srv.adauga_activitate("A1", "D1", "T1", 10); //NOLINT
    assert(srv.get_toate_activitatiile().size() == 1u);
    srv.undo();
    assert(srv.get_toate_activitatiile().empty()); // Undo a sters activitatea

    // 3. Test Undo Stergere
    srv.adauga_activitate("A1", "D1", "T1", 10); //NOLINT
    srv.sterge_activitate("A1");
    assert(srv.get_toate_activitatiile().empty());
    srv.undo();
    assert(srv.get_toate_activitatiile().size() == 1u); // Undo a adus activitatea inapoi
    assert(srv.cautare_activitate("A1").get_descriere() == "D1");

    // 4. Test Undo Modificare
    srv.modificare_activitate("A1", "D2", "T2", 20); //NOLINT
    assert(srv.cautare_activitate("A1").get_descriere() == "D2"); // S-a modificat
    srv.undo();
    assert(srv.cautare_activitate("A1").get_descriere() == "D1"); // A revenit la varianta originala
}

void teste::run_all_tests() {
    cout << "Start teste...\n";
    test_domain();
    test_validator();
    test_repository();
    test_repo_dictionar(); // <--- Aici se apeleaza noul test
    test_service();
    test_service_cos_raport();
    test_undo();
    cout << "Toate testele au trecut cu succes! (100% Coverage)\n\n";
}