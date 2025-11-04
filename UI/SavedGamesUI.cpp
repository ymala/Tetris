//
// Created by Yulia Mala on 23.10.2025.
//

#include "SavedGamesUI.h"

SavedGamesUI::SavedGamesUI(const SavedGameSubscrMethod& game_save_sub_method) {
    x = 500;
    y = 320;

    game_save_sub_method(
        [this](std::string name) {on_game_saved(name);}
        );
}

void SavedGamesUI::on_game_saved(std::string name) {
    text = "Game saved: " + name;
}
