//
// Created by Yulia Mala on 23.10.2025.
//

#ifndef KEYBOARDMEANINGUI_H
#define KEYBOARDMEANINGUI_H
#include "TextUI.h"


class KeyboardMeaningUI: public TextUI {
public:
    KeyboardMeaningUI();
    UIType get_type() const override {return UIType::Text;}
};



#endif //KEYBOARDMEANINGUI_H
