//
// Created by Yulia Mala on 29.10.2025.
//

#include "ZTetromino.h"

ZTetromino::ZTetromino(TetrominoColor color, Point anchor_coords):
    BaseTetromino(color, anchor_coords) {
    offset_coords = {{-1, 0}, {0, 0}, {0, 1}, {1, 1}};
};
