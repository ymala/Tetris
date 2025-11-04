//
// Created by Yulia Mala on 29.10.2025.
//

#ifndef JTETROMINO_H
#define JTETROMINO_H
#include "BaseTetromino.h"


class JTetromino: public BaseTetromino {
public:
    JTetromino(TetrominoColor color, Point anchor_coords);

    std::unique_ptr<BaseTetromino> create_instance(
        TetrominoColor color, Point anchor_coords
        ) const override {
        return std::make_unique<JTetromino>(color, anchor_coords);
    }
    TetrominoType get_type() const override {return TetrominoType::J;}

};



#endif //JTETROMINO_H
