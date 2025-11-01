//
// Created by Yulia Mala on 29.10.2025.
//

#ifndef GAMEBOARD_H
#define GAMEBOARD_H
#include <vector>

#include "AllEnums.h"
#include "GameConfig.h"


class BaseTetromino;

class GameBoard {
public:
    int width = config::BOARD_WIDTH_UNITS;
    int height = config::BOARD_HEIGHT_UNITS;

    GameBoard();
    bool is_valid_position(const std::vector<Point>& future_coords) const;
    const std::vector<std::vector<TetrominoColor>>& get_grid() const {return grid;}
    void freeze_tetromino(const BaseTetromino& piece);
    std::vector<int> get_full_lines_indexes() const;
    int clear_full_lines();
private:
    std::vector<std::vector<TetrominoColor>> grid;

    bool is_coord_filled(int x, int y) const;
    bool is_within_boundaries(int x, int y) const;
};



#endif //GAMEBOARD_H
