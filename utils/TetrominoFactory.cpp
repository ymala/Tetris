//
// Created by Yulia Mala on 29.10.2025.
//


#include "TetrominoFactory.h"

#include "../tetromino/ITetromino.h"
#include "../tetromino/JTetromino.h"
#include "../tetromino/LTetromino.h"
#include "../tetromino/OTetromino.h"
#include "../tetromino/STetromino.h"
#include "../tetromino/TTetromino.h"
#include "../tetromino/ZTetromino.h"

TetrominoFactory::TetrominoFactory() {
    prototypes.push_back(std::make_unique<OTetromino>(TetrominoColor::None, Point{0,0}));
    prototypes.push_back(std::make_unique<LTetromino>(TetrominoColor::None, Point{0,0}));
    prototypes.push_back(std::make_unique<ITetromino>(TetrominoColor::None, Point{0,0}));
    prototypes.push_back(std::make_unique<JTetromino>(TetrominoColor::None, Point{0,0}));
    prototypes.push_back(std::make_unique<STetromino>(TetrominoColor::None, Point{0,0}));
    prototypes.push_back(std::make_unique<TTetromino>(TetrominoColor::None, Point{0,0}));
    prototypes.push_back(std::make_unique<ZTetromino>(TetrominoColor::None, Point{0,0}));

    shape_dist = std::uniform_int_distribution<>(0, prototypes.size() - 1);
    color_dist = std::uniform_int_distribution<>(1, colors.size() - 1);
}

std::shared_ptr<BaseTetromino> TetrominoFactory::create(Point anchor_coords) {
    auto& prototype = prototypes[shape_dist(gen)];
    TetrominoColor random_color = colors[color_dist(gen)];

    auto new_tetromino = prototype->create_instance(
        random_color, anchor_coords
        );

    return new_tetromino;
}
