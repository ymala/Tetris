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
    ui_manager = std::make_unique<UIManager>(*this);
    states["playing"] = std::make_unique<PlayingState>(*ui_manager, *this);
    states["main_menu"] = std::make_unique<MainMenuState>(*ui_manager, *this);
    states["pause"]     = std::make_unique<PauseState>(*ui_manager, *this);
    states["game_over"] = std::make_unique<GameOverState>(*ui_manager, *this);

    current_state = states["main_menu"].get();
    current_state->on_enter();

    tetromino_factory = std::make_unique<TetrominoFactory>();
}

void GameEngine::handle_input(ElementaryEvent el_event) {
    current_state->handle_input(el_event);
}

void GameEngine::update(double dt) {
    handle_events();
    current_state->update(dt);
}

const std::vector<UIElement*>& GameEngine::get_visible_ui_elements() const {
    return ui_manager->get_visible_elements();
}


void GameEngine::register_event(VoidGameEvent game_event) {
    event_queue.push(game_event);
}

void GameEngine::handle_events() {
    while (!event_queue.empty()) {
        VoidGameEvent event = event_queue.front();
        event_queue.pop();

        switch (event) {
            case VoidGameEvent::NewGameStarted:
                current_state = states["playing"].get();
                current_state->on_enter();
                break;
            case VoidGameEvent::CurrentGamePaused:
                current_state = states["pause"].get();
                current_state->on_enter();
                break;
            case VoidGameEvent::CurrenGameResumed:
                current_state = states["playing"].get();
                current_state->on_enter();
            default:
                break;
        }
    }
}

std::unique_ptr<BaseTetromino> GameEngine::get_new_tetromino(Point anchor_coords) {
    std::unique_ptr<BaseTetromino> new_piece = tetromino_factory->create(anchor_coords);
    return new_piece;
}

BaseTetromino* GameEngine::get_active_piece() const {
    auto* playing_state = static_cast<PlayingState*>(states.at("playing").get());
    return playing_state->get_active_piece_ptr();
}

void GameEngine::subscribe_to_grid_change(GridCallback callback) {
    grid_subscribers.push_back(std::move(callback));
}

void GameEngine::subscribe_to_score_change(ScoreCallback callback) {
    score_subscribers.push_back(std::move(callback));
}

void GameEngine::subscribe_to_animation_start(AnimationStartCallback callback) {
    anim_start_subscribers.push_back(std::move(callback));
}
void GameEngine::subscribe_to_animation_stop(AnimationStopCallback callback) {
    anim_stop_subscribers.push_back(std::move(callback));
}

void GameEngine::on_grid_changed(const std::vector<std::vector<TetrominoColor>> &grid) {
    for (auto& func: grid_subscribers) {
        func(grid);
    }
}

void GameEngine::on_animation_start(const std::vector<int>& indexes) {
    for (auto& callback : anim_start_subscribers) {
        callback(indexes);
    }
}
void GameEngine::on_animation_stop() {
    for (auto& callback : anim_stop_subscribers) {
        callback();
    }
}


// NewGameStarted,
// SavedGameResumed,
// CurrentGameSaved,
// CurrentGamePaused,
// CurrenGameResumed,
// BoardOverflowed,
// RecordIsBroken,
// ProceedToMainMenu,