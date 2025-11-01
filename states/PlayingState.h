//
// Created by Yulia Mala on 22.10.2025.
//

#ifndef PLAYINGSTATE_H
#define PLAYINGSTATE_H
#include "GameState.h"
#include "../GameBoard.h"


class BaseTetromino;

class PlayingState : public GameState {
public:
    PlayingState(UIManager& ui, GameEngine& game);

    void update(double dt) override;
    void on_enter() override;
    BaseTetromino* get_active_piece_ptr() const {return active_piece.get();}
private:
    Point spawning_point = Point{5, 0};
    PlayingSubState current_substate;
    std::unique_ptr<GameBoard> board;
    std::unique_ptr<BaseTetromino> active_piece = nullptr;
    std::unordered_map<PlayingSubState, std::function<void(double dt)>> update_map;
    double lock_delay_timer = 0;
    double gravity_accumulator = 0;
    bool is_piece_grounded = false;
    double drop_interval = 0.4;
    double animation_timer = 0;

    const double DAS_DELAY = 0.15;
    const double ARR_RATE = 0.07;

    double das_timer_left = 0.0;
    double arr_timer_left = 0.0;
    double das_timer_right = 0.0;
    double arr_timer_right = 0.0;
    double arr_timer_soft_drop = 0.0;

    bool is_left_held = false;
    bool is_right_held = false;
    bool is_soft_drop_held = false;

    bool try_move(Point deltas);

    void update_spawning(double dt);
    void update_falling(double dt);
    void update_animating(double dt);
    void process_command_queue();
    void apply_gravity();
    void handle_can_fall_again();
    void process_quick_movement(double dt);
};



#endif //PLAYINGSTATE_H
