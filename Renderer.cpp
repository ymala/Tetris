//
// Created by Yulia Mala on 22.10.2025.
//

#include "Renderer.h"

#include <iostream>
#include <SFML/Graphics/Text.hpp>

#include "UI/GameBoardUI.h"
#include "UI/TextUI.h"

Renderer::Renderer() {
    init_window();

    if (!font_regular.loadFromFile("/Users/yuliamala/CLionProjects/Tetris/resources/Carlito-Regular.ttf")) {
        throw std::runtime_error("Cannot load font");
    }

    render_map[UIType::Text] = [this](const UIElement& el) {
        const auto& text_el = static_cast<const TextUI&>(el);
        draw_text(text_el);
    };

    render_map[UIType::GameBoard] = [this](const UIElement& el) {
        const auto& board_el = static_cast<const GameBoardUI&>(el);
        draw_game_board(board_el);
    };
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
        auto& foo = render_map[element->get_type()];
        foo(*element);
    }
    window.display();
}


void Renderer::draw_text(const TextUI& text_el) {
    sf::Text text;
    text.setFont(font_regular);
    text.setString(text_el.text);
    text.setCharacterSize(text_el.size);
    text.setPosition(text_el.x, text_el.y);
    window.draw(text);
}

void Renderer::draw_game_board(const GameBoardUI &game_board_el) {

}
