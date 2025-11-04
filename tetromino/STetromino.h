//
// Created by Yulia Mala on 29.10.2025.
//

#ifndef STETROMINO_H
#define STETROMINO_H
#include "BaseTetromino.h"


class STetromino: public BaseTetromino {
public:
    STetromino(TetrominoColor color, Point anchor_coords);

    std::unique_ptr<BaseTetromino> create_instance(
        TetrominoColor color, Point anchor_coords
        ) const override {
        return std::make_unique<STetromino>(color, anchor_coords);
    }
    TetrominoType get_type() const override {return TetrominoType::S;}

};



#endif //STETROMINO_H
