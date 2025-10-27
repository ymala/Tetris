//
// Created by Yulia Mala on 22.10.2025.
//

#ifndef ALLENUMS_H
#define ALLENUMS_H

enum class ElementaryEvent {
    SKeyPressed,
    NKeyPressed,
    UpArrowPressed,
    DownArrowPressed,
    LeftArrowPressed,
    RightArrowPressed,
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
    MoveLeft,
    MoveRight,
    Rotate,
    SoftDrop,
    PauseGame

};

enum class GameEvent {
    NewGameStarted,
    SavedGameResumed,
    CurrentGameSaved,
    CurrentGamePaused,
    CurrenGameResumed,
    BoardOverflowed,
    RecordIsBroken,
    ProceedToMainMenu,
};

enum class UIType {
    Text,
    GameBoard
};

#endif //ALLENUMS_H
