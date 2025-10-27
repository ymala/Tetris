//
// Created by Yulia Mala on 23.10.2025.
//

#ifndef GAMEBOARDUI_H
#define GAMEBOARDUI_H
#include "UIElement.h"


class GameBoardUI: public UIElement {
public:
    UIType get_type() const override {return UIType::GameBoard;}
};



#endif //GAMEBOARDUI_H
