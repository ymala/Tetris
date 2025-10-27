//
// Created by Yulia Mala on 22.10.2025.
//

#include "GameEngine.h"
#include <string>
#include "states/GameOverState.h"
#include "states/PauseState.h"
#include "states/PlayingState.h"
#include "states/MainMenuState.h"


GameEngine::GameEngine() {
    states[("playing")] = std::make_unique<PlayingState>(*ui_manager, *this);
    states[("main_menu")] = std::make_unique<MainMenuState>(*ui_manager, *this);
    states[("pause")]     = std::make_unique<PauseState>(*ui_manager, *this);
    states[("game_over")] = std::make_unique<GameOverState>(*ui_manager, *this);

    current_state = states["main_menu"].get();
    current_state->on_enter();
}

void GameEngine::handle_input(ElementaryEvent el_event) {
    current_state->handle_input(el_event);
}

void GameEngine::update(double dt) {
    current_state->update(dt);
}

const std::vector<UIElement*>& GameEngine::get_visible_ui_elements() const {
    return ui_manager->get_visible_elements();
}

void GameEngine::change_state(GameEvent) {

}


void GameEngine::reset_game_state() {

}

void GameEngine::register_event(GameEvent game_event) {
    event_queue.push(game_event);
}

void GameEngine::handle_event(GameEvent game_event) {

}

