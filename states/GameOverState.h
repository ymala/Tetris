//
// Created by Yulia Mala on 22.10.2025.
//

#ifndef GAMEOVERSTATE_H
#define GAMEOVERSTATE_H
#include "GameState.h"


class GameOverState : public GameState {
public:
    GameOverState(UIManager& ui, GameEngine& game);

     void update(double dt) override;
     void on_enter() override;
};



#endif //GAMEOVERSTATE_H
