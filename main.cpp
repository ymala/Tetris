#include <iostream>
#include <SFML/Graphics.hpp>

#include "GameEngine.h"
#include "InputAdapter.h"
#include "Renderer.h"

int main() {

    sf::Clock my_clock;
    GameEngine game;
    Renderer renderer;
    InputAdapter input_adapter;


    while (renderer.window.isOpen()) {
        sf::Event event{};

        while (renderer.window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                renderer.window.close();

            auto elementary_event = input_adapter.translate(event);
            game.handle_input(elementary_event);
        }

        sf::Time dt = my_clock.restart();
        double dt_sec = dt.asSeconds();

        game.update(dt_sec);

        renderer.render(game);
    }

}



