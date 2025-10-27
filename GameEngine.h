//
// Created by Yulia Mala on 22.10.2025.
//

#ifndef GAMEENGINE_H
#define GAMEENGINE_H
#include <queue>
#include <unordered_map>
#include "AllEnums.h"
#include "states/GameState.h"
#include "UI/UIManager.h"




class GameEngine {
public:
    std::unique_ptr<UIManager> ui_manager = std::make_unique<UIManager>();
    std::unordered_map<std::string, std::unique_ptr<GameState>> states;
    GameState* current_state;

    GameEngine();
    void handle_input(ElementaryEvent el_event);
    void update(double dt);
    void register_event(GameEvent game_event);
    const std::vector<UIElement*>& get_visible_ui_elements() const;

private:
    std::queue<GameEvent> event_queue;
    void change_state(GameEvent);
    void handle_event(GameEvent game_event);
    void reset_game_state();
};



#endif //GAMEENGINE_H
