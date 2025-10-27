//
// Created by Yulia Mala on 22.10.2025.
//

#include "PlayingState.h"
#include "../GameEngine.h"

PlayingState::PlayingState(UIManager &ui, GameEngine& game): GameState(ui, game) {
    event_map[ElementaryEvent::LeftArrowPressed] = GameCommand::MoveLeft;
    event_map[ElementaryEvent::RightArrowPressed] = GameCommand::MoveRight;
    event_map[ElementaryEvent::UpArrowPressed] = GameCommand::Rotate;
    event_map[ElementaryEvent::DownArrowPressed] = GameCommand::SoftDrop;
    event_map[ElementaryEvent::SpacePressed] = GameCommand::PauseGame;
}


void PlayingState::on_enter() {

}


void PlayingState::update(double dt) {

}
