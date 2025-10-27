//
// Created by Yulia Mala on 23.10.2025.
//

#include "UIManager.h"

#include "BestScoreUI.h"
#include "CurrentScoreUI.h"
#include "GameBoardUI.h"
#include "KeyboardMeaningUI.h"
#include "SavedGamesUI.h"


UIManager::UIManager() {
    ui_elements[("best_score")] = std::make_unique<BestScoreUI>();
    ui_elements["saved_games"] = std::make_unique<SavedGamesUI>();
    ui_elements["game_board"] = std::make_unique<GameBoardUI>();
    ui_elements["current_score"] = std::make_unique<CurrentScoreUI>();
    ui_elements["keyboard_meaning"] = std::make_unique<KeyboardMeaningUI>();
}

const std::vector<UIElement*>& UIManager::get_visible_elements() const {
    return visible_elements;
}

void UIManager::hide_all() {
    visible_elements.clear();
}

void UIManager::show(const std::vector<std::string>& names) {
    for (auto& name: names) {
        auto it = ui_elements.find(name);

        if (it != ui_elements.end()) {
            auto ptr = it->second.get();
            if (std::find(
                visible_elements.begin(),
                visible_elements.end(),
                ptr) == visible_elements.end()) {

                visible_elements.push_back(ptr);
                }
        }
        else
            throw std::out_of_range("No such an element in UI elements");
    }
}
