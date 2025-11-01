#include "BaseTetromino.h"
//
// Created by Yulia Mala on 30.10.2025.
//

std::vector<Point> BaseTetromino::get_coords() const {
    std::vector<Point> result;
    result.reserve(offset_coords.size());
    for (const auto& offset : offset_coords) {
        result.push_back(anchor_coords + offset);
    }
    return result;
}

std::vector<Point> BaseTetromino::get_rotated_coords() const {
    std::vector<Point> result;
    result.reserve(offset_coords.size());

    for (const auto& offset : offset_coords) {
        result.push_back(Point{offset.y + anchor_coords.x, -offset.x + anchor_coords.y});
    }
    return result;
}

void BaseTetromino::rotate() {
    auto rotated_coords = get_rotated_coords();
    offset_coords.clear();

    for (const auto& abs_coord : rotated_coords) {
        offset_coords.push_back(abs_coord - anchor_coords);
    }
}


void BaseTetromino::move(Point deltas) {
    anchor_coords += deltas;
}
