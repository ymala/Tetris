//
// Created by Yulia Mala on 22.10.2025.
//

#ifndef INPUTADAPTER_H
#define INPUTADAPTER_H
#include <queue>
#include <SFML/Window/Keyboard.hpp>

#include "AllEnums.h"
#include "Renderer.h"


class InputAdapter {
    std::queue<ElementaryEvent> elementary_events_queue;
    std::unordered_map<sf::Keyboard::Key, ElementaryEvent> event_map {
        {sf::Keyboard::Left,  ElementaryEvent::LeftArrowPressed},
        {sf::Keyboard::Right, ElementaryEvent::RightArrowPressed},
        {sf::Keyboard::Up,    ElementaryEvent::UpArrowPressed},
        {sf::Keyboard::Down,  ElementaryEvent::DownArrowPressed},
        {sf::Keyboard::Space, ElementaryEvent::SpacePressed},
        {sf::Keyboard::S,     ElementaryEvent::SKeyPressed},
        {sf::Keyboard::Enter, ElementaryEvent::EnterPressed},
        {sf::Keyboard::N,     ElementaryEvent::NKeyPressed},
        {sf::Keyboard::Escape, ElementaryEvent::EscapePressed}
    };
public:
    ElementaryEvent translate(sf::Event event);
};



#endif //INPUTADAPTER_H
