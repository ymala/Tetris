//
// Created by Yulia Mala on 07.11.2025.
//

#include "Game.h"

#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Window/Event.hpp>

#include "GameEngine.h"
#include "Renderer.h"
#include "utils/InputAdapter.h"


void Game::run() {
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

            ElementaryEvent elementary_event = input_adapter.translate(event);

            if (elementary_event != ElementaryEvent::None) {
                game.handle_input(elementary_event);
            }
        }
        auto stateful_events = input_adapter.poll_stateful_input();
        for (const auto& stateful_event : stateful_events) {
            game.handle_input(stateful_event);
        }

        sf::Time dt = my_clock.restart();
        double dt_sec = dt.asSeconds();

        game.update(dt_sec);

        renderer.render(game);
    }
}
