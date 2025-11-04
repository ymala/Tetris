//
// Created by Yulia Mala on 23.10.2025.
//

#ifndef GAMEBOARDUI_H
#define GAMEBOARDUI_H
#include <SFML/Graphics/RectangleShape.hpp>

#include "UIElement.h"
#include "../GameBoard.h"
#include "../GameConfig.h"


class GameBoardUI: public UIElement {
public:
    GameBoardUI(
        const GridSubscribeMethod& grid_change_sub,
        const AnimStartSubscrMethod& anim_start_sub,
        const AnimStopSubscrMethod& anim_stop_sub
        );
    sf::RectangleShape game_board_panel;

    UIType get_type() const override {return UIType::GameBoard;}
    void on_grid_updated(const std::vector<std::vector<TetrominoColor>>& grid);
    void on_animation_started(const std::vector<int>& indexes);
    void on_animation_stoped();
    const std::vector<std::vector<TetrominoColor>>& get_grid_data() const {return grid_data;}
    bool is_line_animating(int line_index) const;
    bool is_animation_active() const;

private:
    std::vector<std::vector<TetrominoColor>> grid_data;
    std::vector<int> animating_lines_indexes;
    const float inner_w = config::BLOCK_SIZE_PIXELS * config::BOARD_WIDTH_UNITS;
    const float inner_h = config::BLOCK_SIZE_PIXELS * config::BOARD_VISIBLE_HEIGHT_UNITS;
    const float border  = config::BOARD_BORDER_THICK;
};



#endif //GAMEBOARDUI_H
