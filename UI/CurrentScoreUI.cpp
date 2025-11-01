//
// Created by Yulia Mala on 23.10.2025.
//

#include "CurrentScoreUI.h"

CurrentScoreUI::CurrentScoreUI() {
    x = 500;
    y = 120;
    text = "Current score: " + std::to_string(current_score) +
        "\nCurrent level: " + std::to_string(current_level);
}
