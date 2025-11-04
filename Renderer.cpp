//
// Created by Yulia Mala on 22.10.2025.
//

#include "Renderer.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>

#include "UI/GameBoardUI.h"
#include "UI/TextUI.h"

Renderer::Renderer() {
    init_window();

    if (!font_regular.loadFromFile("/Users/yuliamala/CLionProjects/Tetris/resources/Carlito-Regular.ttf")) {
        throw std::runtime_error("Cannot load font");
    }

    const float scale_factor = config::BLOCK_SIZE_PIXELS / config::PNG_TEXTURE_SIZE;
    block_sprite.setScale(scale_factor, scale_factor);

    block_textures[TetrominoColor::Aqua].loadFromFile("../resources/aqua.png");
    block_textures[TetrominoColor::Blue].loadFromFile("../resources/blue.png");
    block_textures[TetrominoColor::Green].loadFromFile("../resources/green.png");
    block_textures[TetrominoColor::Grey].loadFromFile("../resources/grey.png");
    block_textures[TetrominoColor::Lime].loadFromFile("../resources/lime.png");
    block_textures[TetrominoColor::Orange].loadFromFile("../resources/orange.png");
    block_textures[TetrominoColor::Pink].loadFromFile("../resources/pink.png");
    block_textures[TetrominoColor::Red].loadFromFile("../resources/red.png");
    block_textures[TetrominoColor::Violet].loadFromFile("../resources/violet.png");
    block_textures[TetrominoColor::Yellow].loadFromFile("../resources/yellow.png");
}

void Renderer::init_window() {
    sf::VideoMode mode(800, 600);
    window.create(mode, "Tetris", sf::Style::Default);
    window.setFramerateLimit(60);
}

void Renderer::render(GameEngine& game) {
    window.clear(sf::Color(128, 128, 128));
    const auto& ui_elements = game.get_visible_ui_elements();

    for (auto& element: ui_elements) {
        UIType el_type = element->get_type();
        switch (el_type) {
            case UIType::Text: {
                auto text_el = static_cast<TextUI*>(element);
                draw_text(*text_el);
                break;
            }
            case UIType::GameBoard: {
                auto board_el = static_cast<GameBoardUI*>(element);
                BaseTetromino* active_piece = game.get_active_piece();
                draw_game_board(*board_el, active_piece);
                break;
            }
        }
    }
    window.display();
}


void Renderer::draw_text(const TextUI& text_el) {
    sf::Text text;
    text.setFont(font_regular);
    text.setString(text_el.text);
    text.setCharacterSize(text_el.size);
    text.setPosition(text_el.x, text_el.y);
    // text.setOutlineColor(sf::Color::Black);
    // text.setOutlineThickness(1.0f);

    sf::Text shadow = text;

    // 3. Налаштовуємо тінь
    const float shadow_offset = 1.5f;
    shadow.setPosition(text_el.x + shadow_offset, text_el.y + shadow_offset);
    shadow.setFillColor(sf::Color(0, 0, 0, 120));

    window.draw(shadow);
    window.draw(text);
}

void Renderer::draw_game_board(
    const GameBoardUI &game_board_el, BaseTetromino* active_piece
    ) {
    window.draw(game_board_el.game_board_panel);

    draw_frozen_grid(game_board_el);

    if (active_piece) {
        draw_active_piece(game_board_el, *active_piece);
    }
}

void Renderer::draw_active_piece(
    const GameBoardUI& game_board_el, const BaseTetromino& active_piece
    ) {

    block_sprite.setTexture(block_textures[active_piece.color]);

    std::vector<Point> coords = active_piece.get_coords();

    for (const Point& p : coords) {
        if (p.y < config::BOARD_BUFFER_HEIGHT) {
            continue;
        }
        int visible_y = p.y - config::BOARD_BUFFER_HEIGHT;

        sf::Vector2f screen_pos(
            game_board_el.x + (p.x * config::BLOCK_SIZE_PIXELS) + config::BOARD_BORDER_THICK,
            game_board_el.y + (visible_y * config::BLOCK_SIZE_PIXELS) + config::BOARD_BORDER_THICK
            );

        block_sprite.setPosition(screen_pos);

        window.draw(block_sprite);
    }
}


void Renderer::draw_frozen_grid(const GameBoardUI &game_board_el) {

    auto& grid_data = game_board_el.get_grid_data();

    if (!game_board_el.is_animation_active()) {
        animation_frame_counter = 0;

        for (int y = config::BOARD_BUFFER_HEIGHT; y < grid_data.size(); y++) {
            draw_grid_row(game_board_el, grid_data[y], y);
        }
    } else {
        animation_frame_counter++;
        bool is_blink_on = (animation_frame_counter / 5) % 2 == 0;

        for (int y = 0; y < grid_data.size(); y++) {

            if (!game_board_el.is_line_animating(y)) {
                draw_grid_row(game_board_el, grid_data[y], y);
            } else if (is_blink_on) draw_grid_row(game_board_el, grid_data[y], y);

        }
    }
}

void Renderer::draw_grid_row(
    const GameBoardUI& game_board_el,
    const std::vector<TetrominoColor>& row_data,
    int y_index) {

    int visible_y = y_index - config::BOARD_BUFFER_HEIGHT;

    for (int x = 0; x < row_data.size(); x++) {

        TetrominoColor color = row_data[x];
        if (color != TetrominoColor::None) {

            block_sprite.setTexture(block_textures[color]);

            sf::Vector2f screen_pos(
                game_board_el.x + (x * config::BLOCK_SIZE_PIXELS) + config::BOARD_BORDER_THICK,
                game_board_el.y + (visible_y * config::BLOCK_SIZE_PIXELS) + config::BOARD_BORDER_THICK
            );

            block_sprite.setPosition(screen_pos);
            window.draw(block_sprite);
        }
    }
}