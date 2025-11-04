//
// Created by Yulia Mala on 23.10.2025.
//

#ifndef SAVEDGAMESUI_H
#define SAVEDGAMESUI_H
#include "TextUI.h"


class SavedGamesUI: public TextUI {
public:
    explicit SavedGamesUI(const SavedGameSubscrMethod& game_save_sub_method);
    UIType get_type() const override {return UIType::Text;}
    void on_game_saved(std::string name);
};



#endif //SAVEDGAMESUI_H
