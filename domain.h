//
// Created by Beatrice on 3/27/26.
//

#ifndef LAB6_DOMAIN_H
#define LAB6_DOMAIN_H


#include <string>
using std::string;


class activitate {

private:

    string titlu;
    string descriere;
    string tip;
    double durata;

public:

    const string& get_titlu() const;
    const string& get_descriere() const;
    const string& get_tip() const;
    double get_durata() const;

    //constructor
    activitate(const string& titlu,const string& descriere,const string& tip, double durata);

    activitate(const activitate& ot);
    activitate(activitate&& ot) noexcept;
    activitate& operator=(const activitate& ot);
    activitate& operator=(activitate&& ot) noexcept;                
    ~activitate() = default;
};


#endif //LAB6_DOMAIN_H