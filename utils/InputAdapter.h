//
// Created by Yulia Mala on 22.10.2025.
//

#ifndef INPUTADAPTER_H
#define INPUTADAPTER_H
#include <queue>
#include <SFML/Window/Keyboard.hpp>

#include "AllEnums.h"
#include "../Renderer.h"

struct KeyState {
    bool is_left_pressed = false;
    bool is_right_pressed = false;
    bool is_down_pressed = false;
};


class InputAdapter {
public:
    ElementaryEvent translate(sf::Event event);
    std::vector<ElementaryEvent> poll_stateful_input();
private:
    std::queue<ElementaryEvent> elementary_events_queue;
    std::unordered_map<sf::Keyboard::Key, ElementaryEvent> event_map {
        {sf::Keyboard::Up,    ElementaryEvent::UpArrowPressed},
        {sf::Keyboard::Space, ElementaryEvent::SpacePressed},
        {sf::Keyboard::S,     ElementaryEvent::SKeyPressed},
        {sf::Keyboard::Enter, ElementaryEvent::EnterPressed},
        {sf::Keyboard::N,     ElementaryEvent::NKeyPressed},
        {sf::Keyboard::Escape, ElementaryEvent::EscapePressed},
        {sf::Keyboard::M, ElementaryEvent::MPressed}
    };

    KeyState previous_key_state;
};



#endif //INPUTADAPTER_H
