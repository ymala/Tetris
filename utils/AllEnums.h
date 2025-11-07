//
// Created by Yulia Mala on 22.10.2025.
//

#pragma once
#include <functional>

enum class TetrominoColor;

using GridCallback = std::function<void(const std::vector<std::vector<TetrominoColor>>&)>;
using ScoreCallback = std::function<void(long, int)>;
using BestScoreCallback = std::function<void(long)>;
using AnimationStartCallback = std::function<void(const std::vector<int>&)>;
using AnimationStopCallback = std::function<void()>;
using GameSavedCallback = std::function<void(const std::string&)>;

using AnimStartSubscrMethod = std::function<void(AnimationStartCallback)>;
using AnimStopSubscrMethod = std::function<void(AnimationStopCallback)>;
using GridSubscribeMethod = std::function<void(GridCallback)>;
using ScoreSubscribeMethod = std::function<void(ScoreCallback)>;
using BestScoreSubscrMethod = std::function<void(BestScoreCallback)>;
using SavedGameSubscrMethod = std::function<void(GameSavedCallback)>;

struct Point {
    int x;
    int y;

    Point operator+(const Point& other) const {
        return {x + other.x, y + other.y};
    }
    Point operator-(const Point& other) const {
        return {x - other.x, y - other.y};
    }
    Point& operator+=(const Point& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    Point& operator-=(const Point& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

};

enum class ElementaryEvent {
    SKeyPressed,
    NKeyPressed,
    UpArrowPressed,
    DownArrowPressed,
    DownArrowReleased,
    LeftArrowPressed,
    LeftArrowReleased,
    RightArrowPressed,
    RightArrowReleased,
    SpacePressed,
    EscapePressed,
    EnterPressed,
    MPressed,
    None
};

enum class GameCommand {
    StartNewGame,
    ResumeSavedGame,
    ToMainMenu,
    ResumeCurrentGame,
    SaveGame,
    PauseGame,
    MoveLeftStarted,
    MoveLeftStopped,
    MoveRightStarted,
    MoveRightStopped,
    SoftDropStarted,
    SoftDropStopped,
    Rotate,
    MusicOnOff
};

enum class VoidGameEvent {
    NewGameStarted,
    SavedGameResumed,
    CurrentGamePaused,
    CurrenGameResumed,
    BoardOverflowed,
    ProceedToMainMenu,
    MusicOnOff
};

enum class UIType {
    Text,
    GameBoard
};

enum class PlayingSubState {
    Spawning,
    Falling,
    Animating
};

enum class GameStateType {
    GameOver,
    MainMenu,
    Pause,
    Playing
};

enum class TetrominoColor {
    None,
    Aqua,
    Blue,
    Green,
    Grey,
    Lime,
    Orange,
    Pink,
    Red,
    Violet,
    Yellow
};

enum class TetrominoType {
    I,
    J,
    L,
    O,
    S,
    T,
    Z
};

