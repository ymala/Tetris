//
// Created by Yulia Mala on 22.10.2025.
//

#ifndef ALLENUMS_H
#define ALLENUMS_H
#include <functional>

enum class TetrominoColor;


using GridCallback = std::function<void(const std::vector<std::vector<TetrominoColor>>&)>;
using ScoreCallback = std::function<void(int, int)>;
using AnimationStartCallback = std::function<void(const std::vector<int>&)>;
using AnimationStopCallback = std::function<void()>;
using AnimStartSubscrMethod = std::function<void(AnimationStartCallback)>;
using AnimStopSubscrMethod = std::function<void(AnimationStopCallback)>;

using GridSubscribeMethod = std::function<void(GridCallback)>;
using ScoreSubscribeMethod = std::function<void(ScoreCallback)>;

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
    Rotate
};

enum class VoidGameEvent {
    NewGameStarted,
    SavedGameResumed,
    CurrentGamePaused,
    CurrenGameResumed,
    BoardOverflowed,
    ProceedToMainMenu,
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

#endif //ALLENUMS_H
