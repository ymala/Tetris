//
// Created by Yulia Mala on 22.10.2025.
//

#ifndef RENDERER_H
#define RENDERER_H
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

#include "GameEngine.h"
#include "UI/UIElement.h"
#include "AllEnums.h"
#include "UI/GameBoardUI.h"
#include "UI/TextUI.h"


class Renderer {
    std::unordered_map<UIType, std::function<void(const UIElement&)>> render_map;
    sf::Font font_regular;

    void init_window();
    void draw_text(const TextUI& text_el);
    void draw_game_board(const GameBoardUI& game_board_el);
public:
    Renderer();
    void render(GameEngine& game);
    sf::RenderWindow window;
};



#endif //RENDERER_H
