//
// Created by Yulia Mala on 29.10.2025.
//

#ifndef OTETROMINO_H
#define OTETROMINO_H
#include "BaseTetromino.h"


class OTetromino: public BaseTetromino {
public:
    OTetromino(TetrominoColor color, Point anchor_coords);

    std::unique_ptr<BaseTetromino> create_instance(
        TetrominoColor color, Point anchor_coords
        ) const override {
        return std::make_unique<OTetromino>(color, anchor_coords);
    }

    std::vector<Point> get_rotated_coords() const override;

    TetrominoType get_type() const override {return TetrominoType::O;}


};



#endif //OTETROMINO_H
