//
// Created by Yulia Mala on 29.10.2025.
//

#pragma once
#include <vector>

#include "utils/AllEnums.h"
#include "GameConfig.h"

struct BoardMemento {
    int width = config::BOARD_WIDTH_UNITS;
    int logical_height = config::BOARD_LOGICAL_HEIGHT;
    int buffer_height = config::BOARD_BUFFER_HEIGHT;
    TetrominoColor grid[config::BOARD_LOGICAL_HEIGHT][config::BOARD_WIDTH_UNITS];
};

class BaseTetromino;

class GameBoard {
public:
    int width = config::BOARD_WIDTH_UNITS;
    int height = config::BOARD_LOGICAL_HEIGHT;

    GameBoard();
    bool is_valid_position(const std::vector<Point>& future_coords) const;
    const std::vector<std::vector<TetrominoColor>>& get_grid() const {return grid;}
    void freeze_tetromino(const BaseTetromino& piece);
    std::vector<int> get_full_lines_indexes() const;
    int clear_full_lines();
    BoardMemento get_memento();
    void restore_from_memento(BoardMemento memento);
private:
    std::vector<std::vector<TetrominoColor>> grid;

    bool is_coord_filled(int x, int y) const;
    bool is_within_boundaries(int x, int y) const;
};
