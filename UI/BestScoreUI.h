//
// Created by Yulia Mala on 23.10.2025.
//

#ifndef BESTSCOREUI_H
#define BESTSCOREUI_H
#include "TextUI.h"


class BestScoreUI: public TextUI{
public:
    explicit BestScoreUI(const BestScoreSubscrMethod& score_sub_method);
    long best_score = 0;
    UIType get_type() const override {return UIType::Text;}
    void on_best_score_updated(long new_score);
};



#endif //BESTSCOREUI_H
