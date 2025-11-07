//
// Created by Yulia Mala on 22.10.2025.
//

#pragma once

#include "GameState.h"


class MainMenuState : public GameState {
public:
    MainMenuState(UIManager& ui, GameEngine& game);

    void update(double dt) override;
    void on_enter() override;
    };
