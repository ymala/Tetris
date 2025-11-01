//
// Created by Yulia Mala on 29.10.2025.
//

#include "STetromino.h"

STetromino::STetromino(TetrominoColor color, Point anchor_coords):
    BaseTetromino(color, anchor_coords) {
    offset_coords = {{0, 0}, {1, 0}, {-1, 1}, {0, 1}};
};