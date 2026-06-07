    // #include "repository.h"
    // #include "validator.h"
    // #include "service.h"
    // #include "ui.h"
    // #include "tests.h"
    // int main() {
    //
    //     teste t;
    //     t.run_all_tests();
    //
    //     repository repo;
    //    //RepoDictionar repo{0.0};
    //     validator val;
    //     service srv{ repo, val };
    //     ui ui1{ srv };
    //
    //     ui1.run();
    //     return 0;
    // }

    #include <QApplication>
    #include "GUI.h"
    #include "service.h"
    #include "repository.h"
    #include "validator.h"
    int main(int argc, char *argv[]) {
        QApplication a(argc, argv);

        repository repo;
        validator valid;
        service srv{repo, valid};

        GUI fereastra{srv};

        fereastra.show();

        return a.exec();//bucla infinita care asteapta sa dam click pe butoane
    }