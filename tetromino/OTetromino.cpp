//
// Created by Yulia Mala on 29.10.2025.
//

#include "OTetromino.h"

OTetromino::OTetromino(TetrominoColor color, Point anchor_coords):
    BaseTetromino(color, anchor_coords) {
    offset_coords = {{0, 0}, {1, 0}, {0, 1}, {1, 1}};
};

std::vector<Point> OTetromino::get_rotated_coords() const {
    return get_coords();
}
