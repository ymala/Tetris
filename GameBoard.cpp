//
// Created by Yulia Mala on 29.10.2025.
//

#include "GameBoard.h"

#include "tetromino/BaseTetromino.h"

GameBoard::GameBoard() {
    grid = std::vector<std::vector<TetrominoColor>>(
        height,
        std::vector<TetrominoColor>(width, TetrominoColor::None)
);
}


bool GameBoard::is_valid_position(const std::vector<Point>& future_coords) const {
    for (const Point& p : future_coords) {

        if (!is_within_boundaries(p.x, p.y)) {
            return false;
        }
        if (is_coord_filled(p.x, p.y)) {
            return false;
        }
    }
    return true;
}

bool GameBoard::is_coord_filled(int x, int y) const {
    return grid[y][x] != TetrominoColor::None;
}

bool GameBoard::is_within_boundaries(int x, int y) const {
    return ((x >= 0) && (x < width) && (y >= 0) && (y < height));
}

void GameBoard::freeze_tetromino(const BaseTetromino& piece) {
    auto coords = piece.get_coords();
    for (const auto& point: coords) {
        grid[point.y][point.x] = piece.color;
    }
}

std::vector<int> GameBoard::get_full_lines_indexes() const {
    std::vector<int> full_rows;

    for (int i = 0; i < grid.size(); ++i) {
        const auto& row = grid[i];
        bool full = std::all_of(
            row.begin(),
            row.end(),
            [](TetrominoColor c) { return c != TetrominoColor::None;}
            );
        if (full)
            full_rows.push_back(i);
    }
    return full_rows;
}

int GameBoard::clear_full_lines() {
    const auto indexes = get_full_lines_indexes();
    int num_lines_cleared = indexes.size();

    if (num_lines_cleared == 0) return 0;

    int write_row = grid.size() - 1;

    for (int read_row = grid.size() - 1; read_row >= 0; read_row--) {

        bool is_line_full = std::find(
            indexes.begin(),
            indexes.end(), read_row
            ) != indexes.end();

        if (!is_line_full) {

            if (write_row != read_row) {
                grid[write_row] = std::move(grid[read_row]);
            }
            write_row--;
        }
    }
    for (int i = 0; i < num_lines_cleared; i++) {
        grid[i] = std::vector<TetrominoColor>(
            config::BOARD_WIDTH_UNITS, TetrominoColor::None
            );
    }
    return num_lines_cleared;
}

BoardMemento GameBoard::get_memento() {
    auto memento = BoardMemento{
        config::BOARD_WIDTH_UNITS,
        config::BOARD_LOGICAL_HEIGHT,
        config::BOARD_BUFFER_HEIGHT,
{}
    };
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            memento.grid[i][j] = grid[i][j];
        }
    }
    return memento;
}

void GameBoard::restore_from_memento(BoardMemento memento) {
    if (memento.width != width || memento.logical_height != height)
    {
        throw std::runtime_error("Different config for saved an current version");
    }
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            grid[i][j] = memento.grid[i][j];
        }
    }
}

