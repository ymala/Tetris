//
// Created by Yulia Mala on 29.10.2025.
//

#ifndef ZTETROMINO_H
#define ZTETROMINO_H
#include "BaseTetromino.h"


class ZTetromino: public BaseTetromino {
public:
    ZTetromino(TetrominoColor color, Point anchor_coords);

    std::unique_ptr<BaseTetromino> create_instance(
        TetrominoColor color, Point anchor_coords
        ) const override {
        return std::make_unique<ZTetromino>(color, anchor_coords);
    }
    TetrominoType get_type() const override {return TetrominoType::Z;}
};



#endif //ZTETROMINO_H
