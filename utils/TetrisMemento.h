//
// Created by Yulia Mala on 03.11.2025.
//

#ifndef TETRISMEMENTO_H
#define TETRISMEMENTO_H
#include "AllEnums.h"
#include "../GameBoard.h"


struct TetrisMemento {
    std::time_t save_timestamp;

    PlayingSubState current_substate;
    double lock_delay_timer;
    double gravity_accumulator;
    bool is_piece_grounded;
    bool lock_timer_is_active;
    double animation_timer;
    int current_level;
    int current_score;

    BoardMemento board;

    TetrominoType active_piece_type;
    TetrominoColor active_piece_color;
    Point active_piece_anchor_coords;
};








#endif //TETRISMEMENTO_H
