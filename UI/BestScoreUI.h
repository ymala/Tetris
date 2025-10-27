//
// Created by Yulia Mala on 23.10.2025.
//

#ifndef BESTSCOREUI_H
#define BESTSCOREUI_H
#include "TextUI.h"


class BestScoreUI: public TextUI{
public:
    int best_score = 0;
    BestScoreUI();
    UIType get_type() const override {return UIType::Text;}
};



#endif //BESTSCOREUI_H
