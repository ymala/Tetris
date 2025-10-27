//
// Created by Yulia Mala on 22.10.2025.
//

#ifndef PAUSESTATE_H
#define PAUSESTATE_H
#include "GameState.h"


class PauseState : public GameState {
public:
    PauseState(UIManager& ui, GameEngine& game);

    void update(double dt) override;
    void on_enter() override;
};



#endif //PAUSESTATE_H
