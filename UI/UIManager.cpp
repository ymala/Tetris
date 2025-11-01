//
// Created by Yulia Mala on 23.10.2025.
//

#include "UIManager.h"

#include <utility>

#include "BestScoreUI.h"
#include "CurrentScoreUI.h"
#include "GameBoardUI.h"
#include "KeyboardMeaningUI.h"
#include "SavedGamesUI.h"
#include "../GameEngine.h"


UIManager::UIManager(GameEngine& game): game(game) {
    GridSubscribeMethod grid_sub_method =
        [this, &game](GridCallback call_back) {
            game.subscribe_to_grid_change(std::move(call_back));
    };

    AnimStartSubscrMethod anim_start_method =
        [this, &game](AnimationStartCallback cb) {
            game.subscribe_to_animation_start(std::move(cb));
    };

    AnimStopSubscrMethod anim_stop_method =
        [this, &game](AnimationStopCallback cb) {
            game.subscribe_to_animation_stop(std::move(cb));
    };

    ui_elements[("best_score")] = std::make_unique<BestScoreUI>();
    ui_elements["saved_games"] = std::make_unique<SavedGamesUI>();
    ui_elements["game_board"] = std::make_unique<GameBoardUI>(
        grid_sub_method, anim_start_method, anim_stop_method
        );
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


void UIManager::set_text(std::string ui_el_name, std::string text) {
    auto it = ui_elements.find(ui_el_name);

    if (it != ui_elements.end()) {
        auto ptr = it->second.get();

        if (auto text_ui_ptr = dynamic_cast<TextUI*>(ptr)) {
            text_ui_ptr->text = std::move(text);
        } else throw std::out_of_range("Trying to set text for non-text UI element");
    } else throw std::out_of_range("No such an element in UI elements");
}
