//
// Created by Yulia Mala on 29.10.2025.
//

#pragma once

#include "BaseTetromino.h"


class JTetromino: public BaseTetromino {
public:
    JTetromino(TetrominoColor color, Point anchor_coords);

    std::shared_ptr<BaseTetromino> create_instance(
        TetrominoColor color, Point anchor_coords
        ) const override {
        return std::make_shared<JTetromino>(color, anchor_coords);
    }
    TetrominoType get_type() const override {return TetrominoType::J;}

};
