//
// Created by Beatrice on 3/27/26.
//

#ifndef LAB6_REPOSITORY_H
#define LAB6_REPOSITORY_H
#include <vector>
#include <string>
#include <unordered_map>
#include <random>
#include "domain.h"

using std::vector;
using std::string;


class repo_exception {
private:
    string msg;
public:
    explicit repo_exception(const string& m): msg(m) {

    }
    string get_message() const{
        return msg;
    }
};

class RepoAbstract {
public:
    virtual void store(const activitate& a) = 0;
    virtual void remove(const string& titlu) = 0;
    virtual void update(const activitate& activitate_noua) = 0;
    virtual const activitate& find(const string& titlu) = 0;
    virtual const vector<activitate>& get_all() const = 0;
    virtual ~RepoAbstract() = default;
};

class repository: public RepoAbstract{

private:
    vector<activitate> activitati;
public:
    void store(const activitate& a);
    void remove(const string& titlu);
    void update(const activitate& activitate_noua);
    const activitate& find(const string& title);
    const vector<activitate>& get_all() const;

};

class RepoDictionar : public RepoAbstract {
private:
    std::unordered_map<string, activitate> activitati;
    double probabilitate;


    mutable vector<activitate> cache;

    void arunca_exceptie_probabilitate() const;

public:
    RepoDictionar(double prob) : probabilitate{prob} {}

    void store(const activitate& a) override;
    void remove(const string& titlu) override;
    void update(const activitate& activitate_noua) override;
    const activitate& find(const string& titlu) override;
    const vector<activitate>& get_all() const override;
};


#endif //LAB6_REPOSITORY_H