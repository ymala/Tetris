//
// Created by Yulia Mala on 23.10.2025.
//

#include "GameBoardUI.h"


GameBoardUI::GameBoardUI(
    const GridSubscribeMethod& grid_change_sub,
    const AnimStartSubscrMethod& anim_start_sub,
    const AnimStopSubscrMethod& anim_stop_sub
    ) {
    x = 70;
    y = 0;

    game_board_panel.setSize({inner_w, inner_h});
    game_board_panel.setPosition(x + border, y + border);
    game_board_panel.setFillColor(sf::Color(200, 200, 200));
    game_board_panel.setOutlineColor(sf::Color(64, 64, 64));
    game_board_panel.setOutlineThickness(border);

    grid_change_sub(
        [this](
            const std::vector<std::vector<TetrominoColor>>& grid
            ){ this->on_grid_updated(grid); }
        );

    anim_start_sub(
        [this](const auto& indexes) { this->on_animation_started(indexes); }
    );

    anim_stop_sub(
        [this]() { this->on_animation_stoped(); }
    );
}

void GameBoardUI::on_grid_updated(const std::vector<std::vector<TetrominoColor>>& grid) {
    grid_data = grid;
}

void GameBoardUI::on_animation_started(const std::vector<int>& indexes) {
    animating_lines_indexes = indexes;
}

void GameBoardUI::on_animation_stoped() {
    animating_lines_indexes.clear();
}

bool GameBoardUI::is_animation_active() const {
    return !animating_lines_indexes.empty();
}

bool GameBoardUI::is_line_animating(int line_index) const {
    return std::find(animating_lines_indexes.begin(),
                     animating_lines_indexes.end(),
                     line_index) != animating_lines_indexes.end();
}