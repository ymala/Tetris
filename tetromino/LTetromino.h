//
// Created by Yulia Mala on 29.10.2025.
//

#ifndef LTETROMINO_H
#define LTETROMINO_H
#include "BaseTetromino.h"


class LTetromino: public BaseTetromino {
public:
    LTetromino(TetrominoColor color, Point anchor_coords);

    std::unique_ptr<BaseTetromino> create_instance(
        TetrominoColor color, Point anchor_coords
        ) const override {
        return std::make_unique<LTetromino>(color, anchor_coords);
    }
    TetrominoType get_type() const override {return TetrominoType::L;}

};



#endif //LTETROMINO_H
