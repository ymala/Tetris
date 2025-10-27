//
// Created by Yulia Mala on 22.10.2025.
//

#include "InputAdapter.h"

#include <SFML/Window/Event.hpp>


ElementaryEvent InputAdapter::translate(sf::Event event) {
    auto it = event_map.find(event.key.code);
    if (it != event_map.end()) {
        ElementaryEvent elementary_event = it->second;
        return elementary_event;
    }
    return ElementaryEvent::None;
}

