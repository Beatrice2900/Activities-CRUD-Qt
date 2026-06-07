#pragma once

class teste {
private:
    void test_domain();
    void test_validator();
    void test_repository();
    void test_repo_dictionar(); // <-- Trebuie adaugat si noul test aici!
    void test_service();
    void test_service_cos_raport();
    void test_undo();

public:
    void run_all_tests();
};