//
// Created by Beatrice on 5/26/26.
//

#ifndef LAB6_OBSERVER_H
#define LAB6_OBSERVER_H

#include <vector>
#include <algorithm>


class Observer {
public:
    //apelata automat cand datele se schimba
    virtual void update() = 0;

    virtual ~Observer() = default;
};

class Observable {
private:
    std::vector<Observer*> observers;
public:
    void addObserver(Observer *obs) {
        observers.push_back(obs);
    }
    void removeObserver(Observer *obs) {
        //fct remove doar rearanjeaza elementele
        observers.erase(std::remove(begin(observers), end(observers), obs), observers.end());
    }
protected:
    void notify() {
        for (auto obs: observers) {
            obs->update();
        }
    }
};



#endif //LAB6_OBSERVER_H
