/*
    inputManager.hpp

    Include file for input manager
*/

#pragma once
#include <unordered_map>
#include "window.hpp"
#include "tetromino.hpp"
#include "board.hpp"

class window;

class inputManager {
    public:
        // Constructor
        inputManager();

        // Check if key is pressed
        bool isKeyPressed(int key);

        // Handles key inputs
        void handleKey(int key, int scancode, int action, int mods);

        // Set window
        void setWindow(window* window);

        // Set gameboard
        void setGameBoard(board* gameBoard);

        // Set tetronimo active piece
        void setTetromino(tetromino* activePiece);

        // Move piece if move is valid
        bool tryMovePiece(glm::ivec3 delta);

        // Rotate piece if move is valid
        bool tryRotatePiece(std::string_view axis, std::string_view direction);

        // Set game over status
        void setGameOver(bool* isGameOver);

        // Set restart request status
        void setRestartRequested(bool* restartRequested);

    private:
        // Stores key states with true for pressed, false for unpressed
        std::unordered_map<int, bool> keyStates;

        // Logs keyhandler events in console when true
        bool logKeyHandler = false;

        // Holds window pointer
        window* mainWindow = nullptr;

        // Holds tetromino pointer
        tetromino* activePiece = nullptr;

        // Holds board pointer
        board* gameBoard = nullptr;

        // Holds game over status pointer
        bool* isGameOver = nullptr;

        // Holds restart request pointer
        bool* restartRequested = nullptr;
};
