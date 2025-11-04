//
// Created by Yulia Mala on 04.11.2025.
//

#ifndef MUSICMANAGER_H
#define MUSICMANAGER_H



// MusicManager.h
#include <random>
#include <SFML/Audio.hpp>

class MusicManager {
public:
    MusicManager();
    void start_track_at_random();
    void pause();
    void resume();
    void stop();
    void music_on();
    void music_off();
private:
    sf::Music music;
    std::random_device rd;
    std::mt19937 gen{rd()};
    std::uniform_int_distribution<> time_dist;
};




#endif //MUSICMANAGER_H
