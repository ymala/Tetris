//
// Created by Yulia Mala on 22.10.2025.
//


#include "InputAdapter.h"

#include <SFML/Window/Event.hpp>


ElementaryEvent InputAdapter::translate(sf::Event event) {
    if (event.type == sf::Event::KeyReleased) {
        auto it = event_map.find(event.key.code);
        if (it != event_map.end()) {
            ElementaryEvent elementary_event = it->second;
            return elementary_event;
        }
    }

    return ElementaryEvent::None;
}

std::vector<ElementaryEvent> InputAdapter::poll_stateful_input() {
    std::vector<ElementaryEvent> generated_events;

    KeyState current_key_state;
    current_key_state.is_left_pressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Left);
    current_key_state.is_right_pressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Right);
    current_key_state.is_down_pressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Down);


    if (current_key_state.is_left_pressed && !previous_key_state.is_left_pressed) {
        generated_events.push_back(ElementaryEvent::LeftArrowPressed);
    }
    else if (!current_key_state.is_left_pressed && previous_key_state.is_left_pressed) {
        generated_events.push_back(ElementaryEvent::LeftArrowReleased);
    }

    if (current_key_state.is_right_pressed && !previous_key_state.is_right_pressed) {
        generated_events.push_back(ElementaryEvent::RightArrowPressed);
    }
    else if (!current_key_state.is_right_pressed && previous_key_state.is_right_pressed) {
        generated_events.push_back(ElementaryEvent::RightArrowReleased);
    }

    if (current_key_state.is_down_pressed && !previous_key_state.is_down_pressed) {
        generated_events.push_back(ElementaryEvent::DownArrowPressed);
    }
    else if (!current_key_state.is_down_pressed && previous_key_state.is_down_pressed) {
        generated_events.push_back(ElementaryEvent::DownArrowReleased);
    }

    previous_key_state = current_key_state;

    return generated_events;
}
