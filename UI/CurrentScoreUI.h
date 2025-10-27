//
// Created by Yulia Mala on 23.10.2025.
//

#ifndef CURRENTSCOREUI_H
#define CURRENTSCOREUI_H
#include "TextUI.h"


class CurrentScoreUI : public TextUI {
public:
    CurrentScoreUI();
    UIType get_type() const override {return UIType::Text;}
    int current_score = 0;
    int current_level = 0;
};



#endif //CURRENTSCOREUI_H
