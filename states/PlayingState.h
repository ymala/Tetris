//
// Created by Yulia Mala on 22.10.2025.
//

#ifndef PLAYINGSTATE_H
#define PLAYINGSTATE_H
#include "GameState.h"
#include "../GameBoard.h"
#include "../utils/TetrisMemento.h"


class BaseTetromino;

class PlayingState : public GameState {
public:
    PlayingState(UIManager& ui, GameEngine& game);

    void update(double dt) override;
    void on_enter() override;
    BaseTetromino* get_active_piece_ptr() const {return active_piece.get();}
    TetrisMemento create_memento();
    void restore_from_memento(TetrisMemento& memento);
private:
    Point spawning_point = Point{config::BOARD_WIDTH_UNITS / 2, 0};
    PlayingSubState current_substate;
    std::unique_ptr<GameBoard> board;
    std::unique_ptr<BaseTetromino> active_piece = nullptr;
    std::unordered_map<PlayingSubState, std::function<void(double dt)>> update_map;
    double lock_delay_timer = 0;
    double gravity_accumulator = 0;
    bool is_piece_grounded = false;
    bool lock_timer_is_active = false;

    double animation_timer = 0;
    int current_level = 1;
    int current_score = 0;
    double get_drop_interval() const;
    static int get_score_needed_for_level(int level);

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
