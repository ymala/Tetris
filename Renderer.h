//
// Created by Yulia Mala on 22.10.2025.
//

#pragma once

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>

#include "GameEngine.h"
#include "utils/AllEnums.h"
#include "UI/GameBoardUI.h"
#include "UI/TextUI.h"


class Renderer {
public:
    Renderer();
    void render(GameEngine& game);
    sf::RenderWindow window;
private:
    sf::Font font_regular;
    std::map<TetrominoColor, sf::Texture> block_textures;
    sf::Sprite block_sprite;
    int animation_frame_counter = 0;

    void init_window();
    void draw_text(const TextUI& text_el);
    void draw_game_board(const GameBoardUI& game_board_el, std::shared_ptr<BaseTetromino> active_piece);
    void draw_frozen_grid(const GameBoardUI& game_board_el);
    void draw_active_piece(const GameBoardUI& game_board_el, const BaseTetromino& active_piece);
    void draw_grid_row(
        const GameBoardUI& game_board_el,
        const std::vector<TetrominoColor>& row_data,
        int y_index
    );
};
