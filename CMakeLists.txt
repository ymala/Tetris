cmake_minimum_required(VERSION 3.31)
project(Tetris LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(SFML_DIR "/opt/homebrew/opt/sfml@2/lib/cmake/SFML")


find_package(SFML 2.6 COMPONENTS system window graphics REQUIRED)
if(NOT SFML_FOUND)
    message(FATAL_ERROR "SFML library not found. Please ensure it is installed via 'brew install sfml@2'.")
endif()


add_executable(Tetris main.cpp
        utils/InputAdapter.cpp
        utils/InputAdapter.h
        GameEngine.cpp
        GameEngine.h
        Renderer.cpp
        Renderer.h
        utils/AllEnums.h
        states/GameState.h
        states/MainMenuState.cpp
        states/MainMenuState.h
        states/GameOverState.cpp
        states/GameOverState.h
        states/PauseState.cpp
        states/PauseState.h
        states/PlayingState.cpp
        states/PlayingState.h
        UI/UIManager.cpp
        UI/UIManager.h
        UI/UIElement.h
        UI/SavedGamesUI.cpp
        UI/SavedGamesUI.h
        UI/BestScoreUI.cpp
        UI/BestScoreUI.h
        UI/GameBoardUI.cpp
        UI/GameBoardUI.h
        UI/KeyboardMeaningUI.cpp
        UI/KeyboardMeaningUI.h
        UI/TextUI.cpp
        UI/TextUI.h
        UI/CurrentScoreUI.cpp
        UI/CurrentScoreUI.h
        states/GameState.cpp
        tetromino/BaseTetromino.h
        tetromino/ITetromino.cpp
        tetromino/ITetromino.h
        tetromino/JTetromino.cpp
        tetromino/JTetromino.h
        tetromino/LTetromino.cpp
        tetromino/LTetromino.h
        tetromino/OTetromino.cpp
        tetromino/OTetromino.h
        tetromino/STetromino.cpp
        tetromino/STetromino.h
        tetromino/TTetromino.cpp
        tetromino/TTetromino.h
        tetromino/ZTetromino.cpp
        tetromino/ZTetromino.h
        utils/TetrominoFactory.cpp
        utils/TetrominoFactory.h
        GameBoard.cpp
        GameBoard.h
        tetromino/BaseTetromino.cpp
        GameConfig.h
        utils/TetrisMemento.h
        utils/SaveLoadManager.cpp
        utils/SaveLoadManager.h
        utils/MusicManager.cpp
        utils/MusicManager.h
        Game.cpp
        Game.h)
set_target_properties(Tetris PROPERTIES MACOSX_BUNDLE_HIGH_RESOLUTION_CAPABLE TRUE)

target_link_libraries(Tetris PRIVATE
        sfml-system
        sfml-window
        sfml-graphics
        sfml-audio
        sfml-network
)