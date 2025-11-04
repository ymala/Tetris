//
// Created by Yulia Mala on 29.10.2025.
//

#ifndef ITETROMINO_H
#define ITETROMINO_H
#include "BaseTetromino.h"


class ITetromino: public BaseTetromino{
public:
    ITetromino(TetrominoColor color, Point anchor_coords);

    std::unique_ptr<BaseTetromino> create_instance(
        TetrominoColor color, Point anchor_coords
        ) const override {
        return std::make_unique<ITetromino>(color, anchor_coords);
    }

    TetrominoType get_type() const override {return TetrominoType::I;}
};


#endif //ITETROMINO_H
