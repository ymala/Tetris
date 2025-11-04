//
// Created by Yulia Mala on 23.10.2025.
//

#include "BestScoreUI.h"

BestScoreUI::BestScoreUI(const BestScoreSubscrMethod& score_sub_method) {
    x = 540;
    y = 50;
    text = "Best score: " + std::to_string(best_score);
    score_sub_method(
        [this] (long new_score) {this->on_best_score_updated(new_score);}
        );
}


void BestScoreUI::on_best_score_updated(long new_score) {
    best_score = new_score;
    text = "Best score: " + std::to_string(best_score);
}
