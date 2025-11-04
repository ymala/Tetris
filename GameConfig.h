//
// Created by Yulia Mala on 30.10.2025.
//

#ifndef GAMECONFIG_H
#define GAMECONFIG_H

namespace config {
    const int BOARD_WIDTH_UNITS = 10;
    const int BOARD_VISIBLE_HEIGHT_UNITS = 18;
    const int BOARD_BUFFER_HEIGHT = 1;
    const int BOARD_LOGICAL_HEIGHT = BOARD_BUFFER_HEIGHT + BOARD_VISIBLE_HEIGHT_UNITS;

    const float BLOCK_SIZE_PIXELS = 32.f;
    const float PNG_TEXTURE_SIZE = 212.f;

    const float BOARD_BORDER_THICK = 12.f;

    const double DAS_DELAY = 0.15;
    const double ARR_RATE = 0.07;

    const std::string SAVED_FILENAME = "tetris.sav";
    const std::string SCORE_FILENAME = "score.sav";

}

#endif //GAMECONFIG_H
