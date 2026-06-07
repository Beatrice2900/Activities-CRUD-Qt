//
// Created by Beatrice on 5/26/26.
//

#include "CosReadOnlyGui.h"
#include <random>

CosReadOnlyGUI::CosReadOnlyGUI(service& srv): srv{srv} {
    srv.addObserver(this);

    this->setWindowTitle("Cos Read(Only) Desen");
    this->setMinimumSize(500, 500);

    this->update();
}

void CosReadOnlyGUI::update() {
    this->repaint();
}

void CosReadOnlyGUI::paintEvent(QPaintEvent* ev) {
    QPainter p{this};
    //p.drawLine(0,0,width(), height());

    int nrActivitati = srv.get_cos_curent().size();

    std::mt19937 mt{ std::random_device{}() };
    std::uniform_int_distribution<> dist_x(0, this->width() - 60);
    std::uniform_int_distribution<> dist_y(0, this->height() - 60);

    std::uniform_int_distribution<> dist_img(0, 4);

    std::vector<QImage> imagini;
    imagini.push_back(QImage("6.jpg"));
    imagini.push_back(QImage("2.jpg"));
    imagini.push_back(QImage("1.jpg"));
    imagini.push_back(QImage("4.jpg"));
    imagini.push_back(QImage("5.jpg"));
    //imagini.push_back(QImage("6.jpg"));

    for (int i=0; i< nrActivitati; i++) {
        int x = dist_x(mt);
        int y = dist_y(mt);

        int index_ales = dist_img(mt);

        p.drawImage(QRect(x, y, 150, 150), imagini[index_ales]);
    }
}
CosReadOnlyGUI::~CosReadOnlyGUI() {
    srv.removeObserver(this);
}