//
// Created by Beatrice on 3/27/26.
//

#ifndef LAB6_VALIDATOR_H
#define LAB6_VALIDATOR_H

#include "domain.h"
#include <string>

using std::string;

class valid_exception {

private:
    string msg;

public:
    explicit valid_exception(const string& m): msg(m){}
    string get_message() const {
        return msg;
    }
};

class validator {

public:
    void valideaza(const activitate& a) const;
};


#endif //LAB6_VALIDATOR_H