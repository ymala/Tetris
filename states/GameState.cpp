//
// Created by Yulia Mala on 27.10.2025.
//

#include "GameState.h"
#include "../GameEngine.h"


void GameState::handle_input(ElementaryEvent elementary_event) {
    auto it = event_map.find(elementary_event);

    if (it != event_map.end()) {
        command_queue.push(it->second);
    }
}
