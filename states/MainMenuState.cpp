//
// Created by Yulia Mala on 22.10.2025.
//

#include "MainMenuState.h"
#include "../GameEngine.h"

MainMenuState::MainMenuState(UIManager &ui, GameEngine& game): GameState(ui, game) {
    event_map[ElementaryEvent::SKeyPressed] = GameCommand::ResumeSavedGame;
    event_map[ElementaryEvent::NKeyPressed] = GameCommand::StartNewGame;
}


void MainMenuState::on_enter() {
    ui_manager.hide_all();
    ui_manager.show({
        "best_score",
        "saved_games",
        "keyboard_meaning"
    });
}


void MainMenuState::update(double dt) {
    while (!command_queue.empty()) {
        GameCommand command = command_queue.front();
        command_queue.pop();

        switch (command) {
            case GameCommand::ResumeSavedGame:
                game.register_event(GameEvent::SavedGameResumed);
                command_queue = std::queue<GameCommand>();
                break;
            case GameCommand::StartNewGame:
                game.register_event(GameEvent::NewGameStarted);
                command_queue = std::queue<GameCommand>();
                break;
            default:
                break;
        }
    }
}
