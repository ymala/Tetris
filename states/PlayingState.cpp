//
// Created by Yulia Mala on 22.10.2025.
//

#include "PlayingState.h"
#include "../GameEngine.h"

PlayingState::PlayingState(UIManager &ui, GameEngine& game): GameState(ui, game) {
    event_map[ElementaryEvent::LeftArrowPressed] = GameCommand::MoveLeftStarted;
    event_map[ElementaryEvent::LeftArrowReleased] = GameCommand::MoveLeftStopped,
    event_map[ElementaryEvent::RightArrowPressed] = GameCommand::MoveRightStarted;
    event_map[ElementaryEvent::RightArrowReleased] = GameCommand::MoveRightStopped;
    event_map[ElementaryEvent::DownArrowPressed] = GameCommand::SoftDropStarted;
    event_map[ElementaryEvent::DownArrowReleased] = GameCommand::SoftDropStopped;
    event_map[ElementaryEvent::UpArrowPressed] = GameCommand::Rotate;
    event_map[ElementaryEvent::SpacePressed] = GameCommand::PauseGame;

    current_substate = PlayingSubState::Spawning;

    board = std::make_unique<GameBoard>();

    update_map[PlayingSubState::Animating] = [this](double dt) {
        update_animating(dt);
    };
    update_map[PlayingSubState::Spawning] = [this](double dt) {
        update_spawning(dt);
    };
    update_map[PlayingSubState::Falling] = [this](double dt) {
        update_falling(dt);
    };

}

void PlayingState::on_enter() {
    ui_manager.hide_all();
    ui_manager.show(
        {"best_score",
            "current_score",
            "game_board",
            "keyboard_meaning"}
        );
    ui_manager.set_text(
    "keyboard_meaning",
    std::string("Press Space --> to pause this game"));

    is_left_held = false;
    is_right_held = false;
    is_soft_drop_held = false;
}


void PlayingState::update(double dt) {
    auto& foo = update_map[current_substate];
    foo(dt);
}


void PlayingState::update_spawning(double dt) {
    auto new_piece = game.get_new_tetromino(spawning_point);
    auto coords = new_piece->get_coords();

    if (board->is_valid_position(coords)) {
        active_piece = std::move(new_piece);

        process_command_queue();
        current_substate = PlayingSubState::Falling;
    } else {
        game.register_event(VoidGameEvent::BoardOverflowed);
        command_queue = std::queue<GameCommand>();
    }
}

void PlayingState::update_animating(double dt) {
    animation_timer -= dt;
    if (animation_timer <= 0) {
        board->clear_full_lines();
        game.on_animation_stop();
        game.on_grid_changed(board->get_grid());
        current_substate = PlayingSubState::Spawning;
    }
}

void PlayingState::update_falling(double dt) {
    process_command_queue();
    process_quick_movement(dt);

    switch (is_piece_grounded) {
        case true:
            lock_delay_timer -= dt;
            if (lock_delay_timer <= 0) {
                is_piece_grounded = false;
                lock_delay_timer = 0;
                board->freeze_tetromino(*active_piece);
                active_piece = nullptr;
                game.on_grid_changed(board->get_grid());

                auto cleared_lines = board->get_full_lines_indexes();
                if (cleared_lines.empty()) {
                    current_substate = PlayingSubState::Spawning;
                } else {
                    animation_timer = drop_interval;
                    current_substate = PlayingSubState::Animating;
                    game.on_animation_start(cleared_lines);
                }
            }
            break;
        case false:
            gravity_accumulator += dt;
            if (gravity_accumulator >= drop_interval) {
                gravity_accumulator -= drop_interval;
                apply_gravity();
            }
            break;
    }
}

void PlayingState::process_command_queue() {
    while (!command_queue.empty()) {
        GameCommand command = command_queue.front();
        command_queue.pop();

        switch (command) {
            case GameCommand::PauseGame:
                game.register_event(VoidGameEvent::CurrentGamePaused);
                command_queue = std::queue<GameCommand>();
                break;
            case GameCommand::Rotate: {
                auto rotated_coords = active_piece->get_rotated_coords();
                if (board->is_valid_position(rotated_coords)) {
                    active_piece->rotate();
                }
                break;
            }
            case GameCommand::MoveLeftStarted:
                try_move(Point{-1, 0});
                is_left_held = true;
                das_timer_left = 0;
                arr_timer_left = 0;
                break;
            case GameCommand::MoveLeftStopped:
                is_left_held = false;
                break;
            case GameCommand::MoveRightStarted:
                try_move(Point{1, 0});
                is_right_held = true;
                das_timer_right = 0;
                arr_timer_right = 0;
                break;
            case GameCommand::MoveRightStopped:
                is_right_held = false;
                break;
            case GameCommand::SoftDropStarted:
                is_soft_drop_held = true;
                arr_timer_soft_drop = 0;
                break;
            case GameCommand::SoftDropStopped:
                is_soft_drop_held = false;
                break;
            default:
                break;
        }
    }
}

void PlayingState::apply_gravity() {
    if (!try_move(Point{0, 1})) {
        is_piece_grounded = true;
        lock_delay_timer = drop_interval * 0.65;
    }
}

void PlayingState::handle_can_fall_again() {
    auto coords_step_down = active_piece->get_coords();
    std::for_each(
        coords_step_down.begin(),
        coords_step_down.end(),
        [](Point& p) {p = p + Point{0, 1};}
    );
    if (board->is_valid_position(coords_step_down)) {
        is_piece_grounded = false;
        lock_delay_timer = 0;
    }
}

bool PlayingState::try_move(Point deltas) {
    auto new_coords = active_piece->get_coords();
    std::for_each(
        new_coords.begin(),
        new_coords.end(),
        [deltas](Point& p) {p += deltas;}
    );
    if (board->is_valid_position(new_coords)) {
        active_piece->move(deltas);

        if (deltas.x != 0 && deltas.y == 0) {
            handle_can_fall_again();
        }
        return true;
    }
    return false;
}

void PlayingState::process_quick_movement(double dt) {
    if (is_left_held) {
        das_timer_left += dt;
        if (das_timer_left >= DAS_DELAY) {
            arr_timer_left += dt;

            if (arr_timer_left >= ARR_RATE) {
                try_move(Point{-1, 0});
                arr_timer_left = 0;
            }
        }
        return;
    }

    if (is_right_held) {
        das_timer_right += dt;
        if (das_timer_right >= DAS_DELAY) {
            arr_timer_right += dt;

            if (arr_timer_right >= ARR_RATE) {
                try_move(Point{1, 0});
                arr_timer_right = 0;
            }
        }
        return;
    }

    if (is_soft_drop_held) {
        arr_timer_soft_drop += dt;

        if (arr_timer_soft_drop>= ARR_RATE) {
            apply_gravity();
        }
    }
}