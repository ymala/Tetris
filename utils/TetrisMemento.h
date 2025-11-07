//
// Created by Yulia Mala on 03.11.2025.
//

#pragma once
#include "AllEnums.h"
#include "../GameBoard.h"


struct TetrisMemento {
    std::time_t save_timestamp = 0;

    PlayingSubState current_substate = PlayingSubState::Spawning;
    double lock_delay_timer = 0;
    double gravity_accumulator = 0;
    bool is_piece_grounded = false;
    bool lock_timer_is_active = false;
    double animation_timer = 0;
    int current_level = 1;
    int current_score = 0;

    BoardMemento board;

    TetrominoType active_piece_type = TetrominoType::I;
    TetrominoColor active_piece_color = TetrominoColor::Blue;
    Point active_piece_anchor_coords = {0, 0};
};
