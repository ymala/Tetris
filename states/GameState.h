//
// Created by Yulia Mala on 22.10.2025.
//

#ifndef GAMESTATE_H
#define GAMESTATE_H
#include <queue>

#include "../utils/AllEnums.h"
#include "../UI/UIManager.h"


class GameEngine;

class GameState {
public:
    virtual ~GameState() = default;
    GameState(UIManager& ui_manager, GameEngine& game) :
    ui_manager(ui_manager), game(game) {};

    UIManager& ui_manager;
    GameEngine& game;
    virtual void handle_input(ElementaryEvent);
    virtual void update(double dt) = 0;
    virtual void on_enter() = 0;

    std::queue<GameCommand> command_queue;
protected:
    std::unordered_map<ElementaryEvent, GameCommand> event_map;
};



#endif //GAMESTATE_H
