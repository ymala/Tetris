//
// Created by Yulia Mala on 04.11.2025.
//


#include "MusicManager.h"

#include <iostream>

MusicManager::MusicManager() {
    music.openFromFile("../resources/track.ogg");
    music.setLoop(true);
}

void MusicManager::start_track_at_random() {
    sf::Time duration = music.getDuration();
    time_dist = std::uniform_int_distribution<>(0, duration.asSeconds());
    float random_seconds = time_dist(gen);
    music.play();
    music.pause();
    music.setPlayingOffset(sf::seconds(random_seconds));
    music.play();

}

void MusicManager::pause() {
    music.pause();
}

void MusicManager::resume() {
    music.play();
}

void MusicManager::stop() {
    music.stop();
}

void MusicManager::music_on() {
    music.setVolume(100);
}

void MusicManager::music_off() {
    music.setVolume(0);
}

