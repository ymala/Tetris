//
// Created by Yulia Mala on 03.11.2025.
//

#ifndef SAVELOADMANAGER_H
#define SAVELOADMANAGER_H
#include <filesystem>

#include "TetrisMemento.h"


class SaveLoadManager {
public:
    std::string save(TetrisMemento& memento);
    TetrisMemento load();
    std::string get_formatted_time(std::time_t timestamp);
    bool is_saved_game() {return std::filesystem::exists(config::SAVED_FILENAME);}
    std::string get_saved_game_formatted_time();
    void save_score(long score);
    long load_score();
};



#endif //SAVELOADMANAGER_H
