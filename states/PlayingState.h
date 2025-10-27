//
// Created by Yulia Mala on 22.10.2025.
//

#ifndef PLAYINGSTATE_H
#define PLAYINGSTATE_H
#include "GameState.h"



class PlayingState : public GameState {
public:
    PlayingState(UIManager& ui, GameEngine& game);

    void update(double dt) override;
    void on_enter() override;

};



#endif //PLAYINGSTATE_H
