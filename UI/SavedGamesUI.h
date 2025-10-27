//
// Created by Yulia Mala on 23.10.2025.
//

#ifndef SAVEDGAMESUI_H
#define SAVEDGAMESUI_H
#include "TextUI.h"


class SavedGamesUI: public TextUI {
public:
    SavedGamesUI();
    UIType get_type() const override {return UIType::Text;}
};



#endif //SAVEDGAMESUI_H
