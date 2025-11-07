//
// Created by Yulia Mala on 23.10.2025.
//

#pragma once
#include "TextUI.h"


class KeyboardMeaningUI: public TextUI {
public:
    KeyboardMeaningUI();
    UIType get_type() const override {return UIType::Text;}
};
