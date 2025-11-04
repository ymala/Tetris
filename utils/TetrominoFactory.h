//
// Created by Yulia Mala on 29.10.2025.
//

#ifndef TETROMINOFACTORY_H
#define TETROMINOFACTORY_H
#include <memory>
#include <random>
#include <vector>

#include "../tetromino/BaseTetromino.h"


class TetrominoFactory {
public:
    TetrominoFactory();
    std::unique_ptr<BaseTetromino> create(Point anchor_coords);
private:
    std::vector<std::unique_ptr<BaseTetromino>> prototypes;
    std::vector<TetrominoColor> colors = {
        TetrominoColor::Aqua,
        TetrominoColor::Blue,
        TetrominoColor::Green,
        TetrominoColor::Grey,
        TetrominoColor::Orange,
        TetrominoColor::Pink,
        TetrominoColor::Yellow,
    };
    std::random_device rd;
    std::mt19937 gen{rd()};
    std::uniform_int_distribution<> shape_dist;
    std::uniform_int_distribution<> color_dist;
};



#endif //TETROMINOFACTORY_H
