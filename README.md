# C++ Tetris

A modular, object-oriented Tetris implementation built with **C++20** and **SFML**.

## 🛠 Tech Stack
* **Language:** C++20
* **Graphics/Audio:** SFML 2.6
* **Build System:** CMake 3.31+

## 🏗 Architecture & Patterns
The codebase is structured to avoid "spaghetti code" common in game loops:

* **State Pattern:** The game logic is split into isolated states (`MainMenu`, `Playing`, `Pause`, `GameOver`) managed by a `GameEngine`.
* **Memento Pattern:** Implements a save/load system (`TetrisMemento`), allowing the game state (board, score, level) to be serialized and restored.
* **Factory Pattern:** `TetrominoFactory` uses prototypes to efficiently spawn new pieces with randomized properties.
* **Callbacks & Event-Driven UI:** The UI system heavily relies on lambdas and callbacks to handle button clicks and state transitions dynamically.
* **Decoupled Rendering:** `Renderer` is independent of the game logic, drawing based on the state provided by the `GameEngine`.

## ✨ Key Features
* **Save & Load System:** Resume your game exactly where you left off.
* **High Score Tracking:** Persistent best score storage.
* **Audio System:** Background music and sound management via `MusicManager`.


<img width="800" height="626" alt="Monosnap Tetris 2026-02-15 02-07-27" src="https://github.com/user-attachments/assets/af7ce508-b852-45ef-8ed7-0470de017782" />
