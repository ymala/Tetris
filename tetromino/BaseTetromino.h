//
// Created by Yulia Mala on 29.10.2025.
//

#ifndef BASETETROMINO_H
#define BASETETROMINO_H
#include <memory>
#include <vector>
#include "../utils/AllEnums.h"


enum class TetrominoColor;

class BaseTetromino {
public:
    BaseTetromino(TetrominoColor color, Point anchor_coords)
    : color(color), anchor_coords(anchor_coords){};
    TetrominoColor color;
    Point anchor_coords;

    virtual ~BaseTetromino() = default;
    virtual std::unique_ptr<BaseTetromino> create_instance(
        TetrominoColor color, Point anchor_coords
        ) const = 0;
    std::vector<Point> get_coords() const;
    virtual std::vector<Point> get_rotated_coords() const;
    virtual TetrominoType get_type() const = 0;
    void rotate();
    void move(Point deltas);

protected:
    std::vector<Point> offset_coords;
};



#endif //BASETETROMINO_H
