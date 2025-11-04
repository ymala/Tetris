//
// Created by Yulia Mala on 22.10.2025.
//

#include "GameOverState.h"
#include "../GameEngine.h"

GameOverState::GameOverState(UIManager &ui, GameEngine& game): GameState(ui, game)  {
    event_map[ElementaryEvent::EnterPressed] = GameCommand::ToMainMenu;
    event_map[ElementaryEvent::NKeyPressed] = GameCommand::StartNewGame;
}


void GameOverState::on_enter() {
    ui_manager.hide_all();
    ui_manager.show(
        {"best_score",
            "current_score",
            "game_board",
            "keyboard_meaning"}
        );
    ui_manager.set_text(
        "keyboard_meaning",
    std::string("THIS GAME IS OVER \n\nN:  start new game \n"
                    "Enter:  return to Main Menu"));
}


void GameOverState::update(double dt) {
    while (!command_queue.empty()) {
        GameCommand command = command_queue.front();
        command_queue.pop();

        switch (command) {
            case GameCommand::ToMainMenu:
                game.register_event(VoidGameEvent::ProceedToMainMenu);
                command_queue = std::queue<GameCommand>();
                break;
            case GameCommand::StartNewGame:
                game.register_event(VoidGameEvent::NewGameStarted);
                command_queue = std::queue<GameCommand>();
                break;
            default:
                break;
        }
    }
}


