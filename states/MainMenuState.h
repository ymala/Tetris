//
// Created by Yulia Mala on 22.10.2025.
//

#ifndef MAINMENUSTATE_H
#define MAINMENUSTATE_H
#include "GameState.h"


class MainMenuState : public GameState {
public:
    MainMenuState(UIManager& ui, GameEngine& game);

    void update(double dt) override;
    void on_enter() override;
    };




#endif //MAINMENUSTATE_H
