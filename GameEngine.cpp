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
    states[GameStateType::Playing] = std::make_unique<PlayingState>(*ui_manager, *this);
    states[GameStateType::MainMenu] = std::make_unique<MainMenuState>(*ui_manager, *this);
    states[GameStateType::Pause]     = std::make_unique<PauseState>(*ui_manager, *this);
    states[GameStateType::GameOver] = std::make_unique<GameOverState>(*ui_manager, *this);

    current_state = GameStateType::MainMenu;
    states[current_state]->on_enter();

    tetromino_factory = std::make_unique<TetrominoFactory>();
    save_load_manager = std::make_unique<SaveLoadManager>();
    music_manager = std::make_unique<MusicManager>();

    if (save_load_manager->is_saved_game()) {
        for (auto& func: game_saved_subscribers) {
            func(save_load_manager->get_saved_game_formatted_time());
        }
    }

    best_score = save_load_manager->load_score();
    on_best_score_updated(best_score);
}


void GameEngine::handle_input(ElementaryEvent el_event) {
    states[current_state]->handle_input(el_event);
}

void GameEngine::update(double dt) {
    handle_events();
    states[current_state]->update(dt);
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
                current_state = GameStateType::Playing;
                states[current_state]->on_enter();
                music_manager->start_track_at_random();
                music_on = true;
                break;
            case VoidGameEvent::CurrentGamePaused:
                current_state = GameStateType::Pause;
                states[current_state]->on_enter();
                music_manager->pause();
                music_on = false;
                break;
            case VoidGameEvent::CurrenGameResumed:
                current_state = GameStateType::Playing;
                states[current_state]->on_enter();
                music_manager->resume();
                break;
            case VoidGameEvent::BoardOverflowed:
                current_state = GameStateType::GameOver;
                states[GameStateType::Playing] = std::make_unique<PlayingState>(*ui_manager, *this);
                states[current_state]->on_enter();
                music_manager->stop();
                music_on = false;
                break;
            case VoidGameEvent::ProceedToMainMenu:
                current_state = GameStateType::MainMenu;
                states[GameStateType::Playing] = std::make_unique<PlayingState>(*ui_manager, *this);
                states[current_state]->on_enter();
                break;
            case VoidGameEvent::SavedGameResumed: {
                TetrisMemento memento = save_load_manager->load();
                states[GameStateType::Playing] = std::make_unique<PlayingState>(*ui_manager, *this);
                current_state = GameStateType::Playing;
                states[current_state]->on_enter();
                auto* playing_state = static_cast<PlayingState*>(states.at(GameStateType::Playing).get());
                playing_state->restore_from_memento(memento);
                music_manager->start_track_at_random();
                music_on = true;
                break;
            }
            case VoidGameEvent::MusicOnOff:
                if (music_on) {
                    music_manager->music_off();
                } else music_manager->music_on();
                music_on = !music_on;
                break;

            default:
                break;
        }
    }
}

std::shared_ptr<BaseTetromino> GameEngine::get_new_tetromino(Point anchor_coords) {
    std::shared_ptr<BaseTetromino> new_piece = tetromino_factory->create(anchor_coords);
    return new_piece;
}

std::shared_ptr<BaseTetromino> GameEngine::get_active_piece() const {
    auto* playing_state = static_cast<PlayingState*>(states.at(GameStateType::Playing).get());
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

void GameEngine::subscribe_to_game_saved(GameSavedCallback callback) {
    game_saved_subscribers.push_back(std::move(callback));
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

void GameEngine::on_score_updated(long score, int level) {
    for (auto& func: score_subscribers) {
        func(score, level);
    }

    if (score > best_score) {
        on_best_score_updated(score);
        save_load_manager->save_score(best_score);
    }
}

void GameEngine::save_game() {
    auto& playing_state_ptr = states.at(GameStateType::Playing);
    auto* playing_state = static_cast<PlayingState*>(playing_state_ptr.get());

    TetrisMemento memento = playing_state->create_memento();

    std::string name = save_load_manager->save(memento);

    for (auto& func: game_saved_subscribers) {
        func(name);
    }
}

void GameEngine::on_best_score_updated(long new_best_score) {
    this->best_score = new_best_score;
    for (auto& func: best_score_subscribers) {
        func(best_score);
    }
}

void GameEngine::subscribe_to_best_score_updated(BestScoreCallback callback) {
    best_score_subscribers.push_back(std::move(callback));
}

