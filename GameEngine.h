//
// Created by Yulia Mala on 22.10.2025.
//

#ifndef GAMEENGINE_H
#define GAMEENGINE_H
#include <queue>
#include <unordered_map>
#include "AllEnums.h"
#include "TetrominoFactory.h"
#include "states/GameState.h"
#include "tetromino/BaseTetromino.h"
#include "UI/UIManager.h"




class GameEngine {
public:
    std::unique_ptr<UIManager> ui_manager;

    GameEngine();
    void handle_input(ElementaryEvent el_event);
    void update(double dt);
    void register_event(VoidGameEvent game_event);
    const std::vector<UIElement*>& get_visible_ui_elements() const;
    std::unique_ptr<BaseTetromino>  get_new_tetromino(Point anchor_coords);
    BaseTetromino* get_active_piece() const;

    void subscribe_to_grid_change(GridCallback callback);
    void subscribe_to_score_change(ScoreCallback callback);
    void subscribe_to_animation_start(AnimationStartCallback callback);
    void subscribe_to_animation_stop(AnimationStopCallback callback);

    void on_grid_changed(const std::vector<std::vector<TetrominoColor>>& grid);
    void on_score_updated(int score, int level);
    void on_animation_start(const std::vector<int>& indexes);
    void on_animation_stop();

private:
    GameState* current_state;
    std::queue<VoidGameEvent> event_queue;
    std::unique_ptr<TetrominoFactory> tetromino_factory;
    std::unordered_map<std::string, std::unique_ptr<GameState>> states;
    std::vector<GridCallback> grid_subscribers;
    std::vector<ScoreCallback> score_subscribers;
    std::vector<AnimationStartCallback> anim_start_subscribers;
    std::vector<AnimationStopCallback> anim_stop_subscribers;

    void handle_events();
    void reset_game_state();
};



#endif //GAMEENGINE_H
