//
// Created by Yulia Mala on 22.10.2025.
//

#include "PauseState.h"
#include "../GameEngine.h"


PauseState::PauseState(UIManager &ui, GameEngine& game): GameState(ui, game) {
    event_map[ElementaryEvent::SpacePressed] = GameCommand::ResumeCurrentGame;
    event_map[ElementaryEvent::SKeyPressed] = GameCommand::SaveGame;
    event_map[ElementaryEvent::EscapePressed] = GameCommand::ToMainMenu;
}


void PauseState::on_enter() {
    ui_manager.hide_all();
    ui_manager.show({
        "best_score",
        "game_board",
        "current_score",
        "keyboard_meaning"
        });
    ui_manager.set_text(
    "keyboard_meaning",
    std::string("Press Spase --> to resume this game \n"
                    "Press S --> to save this game\n"
                    "Press Esc --> to return to Main Menu"));
}


void PauseState::update(double dt) {
    while (!command_queue.empty()) {
        GameCommand command = command_queue.front();
        command_queue.pop();

        switch (command) {
            case GameCommand::ToMainMenu:
                game.register_event(VoidGameEvent::ProceedToMainMenu);
                command_queue = std::queue<GameCommand>();
                break;
            case GameCommand::ResumeCurrentGame:
                game.register_event(VoidGameEvent::CurrenGameResumed);
                command_queue = std::queue<GameCommand>();
                break;
            default:
                break;
        }
    }
}
