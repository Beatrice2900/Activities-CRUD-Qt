//
// Created by Beatrice on 5/26/26.
//

#ifndef LAB6_COSREADONLYGUI_H
#define LAB6_COSREADONLYGUI_H

#include <QWidget>
#include <QPainter>
#include "service.h"
#include "Observer.h"


class CosReadOnlyGUI: public QWidget,public Observer {
private:
    service& srv;
public:
    //constructor
    CosReadOnlyGUI(service& srv);

    void update() override;

    void paintEvent(QPaintEvent* ev) override;

    ~CosReadOnlyGUI();
};



#endif //LAB6_COSREADONLYGUI_H
