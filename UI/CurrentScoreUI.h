//
// Created by Yulia Mala on 23.10.2025.
//

#ifndef CURRENTSCOREUI_H
#define CURRENTSCOREUI_H
#include "TextUI.h"


class CurrentScoreUI : public TextUI {
public:
    explicit CurrentScoreUI(const ScoreSubscribeMethod& score_sub_method);
    UIType get_type() const override {return UIType::Text;}
    int current_score = 0;
    int current_level = 1;

    void on_score_changed(long score, int level);
};



#endif //CURRENTSCOREUI_H
