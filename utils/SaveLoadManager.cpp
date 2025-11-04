//
// Created by Yulia Mala on 03.11.2025.
//

#include "SaveLoadManager.h"

#include <fstream>


std::string SaveLoadManager::save(TetrisMemento& memento) {
    auto now = std::time(nullptr);
    std::string formatted_time = get_formatted_time(now);

    int width = config::BOARD_WIDTH_UNITS;
    int height = config::BOARD_LOGICAL_HEIGHT;

    std::ofstream save_file(config::SAVED_FILENAME, std::ios::binary);

    save_file.write(reinterpret_cast<const char*>(&width), sizeof(width));
    save_file.write(reinterpret_cast<const char*>(&height), sizeof(height));

    save_file.write(reinterpret_cast<const char*>(&memento), sizeof(TetrisMemento));

    save_file.close();
    return formatted_time;
}

TetrisMemento SaveLoadManager::load() {
    std::ifstream loadFile(config::SAVED_FILENAME, std::ios::binary);
    if (!loadFile) {
        throw std::runtime_error("Can't open a file with saved game");
    }

    int saved_width = 0;
    int saved_height = 0;

    loadFile.read(reinterpret_cast<char*>(&saved_width), sizeof(saved_width));
    loadFile.read(reinterpret_cast<char*>(&saved_height), sizeof(saved_height));

    if (saved_width != config::BOARD_WIDTH_UNITS ||
        saved_height != config::BOARD_LOGICAL_HEIGHT)
    {
        loadFile.close();
        throw std::runtime_error("Different config for saved an current version");
    }

    TetrisMemento memento{};
    loadFile.read(reinterpret_cast<char*>(&memento), sizeof(TetrisMemento));

    loadFile.close();
    return memento;
}


std::string SaveLoadManager::get_formatted_time(std::time_t timestamp) {
    std::setlocale(LC_TIME, "C");
    std::tm* local_time = std::localtime(&timestamp);
    char buffer[100];

    std::strftime(buffer, sizeof(buffer), "%d %b %H:%M", local_time);

    return std::string(buffer);
}

std::string SaveLoadManager::get_saved_game_formatted_time() {
    auto memento = load();
    return get_formatted_time(memento.save_timestamp);
}

void SaveLoadManager::save_score(long score) {
    std::ofstream save_file(config::SCORE_FILENAME, std::ios::binary);
    save_file.write(reinterpret_cast<const char*>(&score), sizeof(score));
    save_file.close();
}


long SaveLoadManager::load_score() {
    long saved_score = 0;
    std::ifstream loadFile(config::SCORE_FILENAME, std::ios::binary);
    if (!loadFile) {
        return saved_score;
    }
    loadFile.read(reinterpret_cast<char*>(&saved_score), sizeof(saved_score));
    loadFile.close();
    return saved_score;
}
