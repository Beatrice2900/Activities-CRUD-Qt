//
// Created by Beatrice on 3/27/26.
//
#include <iostream>
#include "domain.h"


activitate::activitate(const string& titlu, const string& descriere, const string& tip, double durata)
    : titlu{titlu}, descriere{descriere}, tip{tip}, durata{durata} {
}
activitate::activitate(const activitate& ot)
    : titlu{ot.titlu}, descriere{ot.descriere}, tip{ot.tip}, durata{ot.durata} {
    std::cout << "[Copy Constructor] S-a facut o copie pentru: " << ot.titlu << "\n";
}
activitate::activitate(activitate&& ot) noexcept
    : titlu{std::move(ot.titlu)}, descriere{std::move(ot.descriere)}, tip{std::move(ot.tip)}, durata{ot.durata} {
}

// 3. Copy Assignment
activitate& activitate::operator=(const activitate& ot) {
    if (this != &ot) {
        titlu = ot.titlu;
        descriere = ot.descriere;
        tip = ot.tip;
        durata = ot.durata;
    }
    return *this;
}

// 4. Move Assignment
activitate& activitate::operator=(activitate&& ot) noexcept {
    if (this != &ot) {
        titlu = std::move(ot.titlu);
        descriere = std::move(ot.descriere);
        tip = std::move(ot.tip);
        durata = ot.durata;
    }
    return *this;
}


const string& activitate::get_titlu() const{
    return titlu;
}

const string& activitate:: get_descriere() const{
    return descriere;
}
const string& activitate::get_tip() const{
    return tip;
}
double activitate::get_durata() const{
    return durata;
}