//
// Created by Yulia Mala on 23.10.2025.
//

#include "CurrentScoreUI.h"

CurrentScoreUI::CurrentScoreUI(const ScoreSubscribeMethod& score_sub_method) {
    x = 540;
    y = 130;

    text = "Current score: " + std::to_string(current_score) +
        "\nCurrent level: " + std::to_string(current_level);

    score_sub_method(
        [this](long score, int level) {this->on_score_changed(score, level); }
        );
}

void CurrentScoreUI::on_score_changed(long score, int level) {
    current_score = score;
    current_level = level;
    text = "Current score: " + std::to_string(current_score) +
        "\nCurrent level: " + std::to_string(current_level);
}
