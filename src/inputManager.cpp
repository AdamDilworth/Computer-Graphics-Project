/*
    inputManager.cpp

    Implementation file for input manager
*/

#include "inputManager.hpp"
#include "window.hpp"
#include "board.hpp"
#include "tetromino.hpp"
#include <GLFW/glfw3.h>
#include <unordered_map>
#include <print>

// Constructor
inputManager::inputManager() {

}

// Returns if key has been pressed
bool inputManager::isKeyPressed(int key) {
    return keyStates[key];
}

// Allows handling of key presses
void inputManager::handleKey(int key, int scancode, int action, int mods) {
    if (!*isGameOver) { // Listeners for game active status only
        // ESC key handler
        if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
            mainWindow->setShouldClose(true);
            if (logKeyHandler) // Log button press
                std::println("ESC pressed");
        }// W key handler
        else if (key == GLFW_KEY_W && action == GLFW_PRESS) {
            if (logKeyHandler) // Log button press
                std::println("W pressed");

            tryRotatePiece("x", "Clockwise");
        }// S key handler
        else if (key == GLFW_KEY_S && action == GLFW_PRESS) {
            if (logKeyHandler) // Log button press
                std::println("S pressed");
            
            tryRotatePiece("x", "CounterClockwise");
        }// A key handler
        else if (key == GLFW_KEY_A && action == GLFW_PRESS) {
            if (logKeyHandler) // Log button press
                std::println("A pressed");
            
            tryRotatePiece("z", "CounterClockwise");
        }// D key handler
        else if (key == GLFW_KEY_D && action == GLFW_PRESS) {
            if (logKeyHandler) // Log button press
                std::println("D pressed");
            
            tryRotatePiece("z", "Clockwise");
        }// Q key handler
        else if (key == GLFW_KEY_Q && action == GLFW_PRESS) {
            if (logKeyHandler) // Log button press
                std::println("Q pressed");
            
            tryRotatePiece("y", "CounterClockwise");
        }// E key handler
        else if (key == GLFW_KEY_E && action == GLFW_PRESS) {
            if (logKeyHandler) // Log button press
                std::println("E pressed");
            
            tryRotatePiece("y", "Clockwise");
        }// Up arrow key handler
        else if (key == GLFW_KEY_UP && action == GLFW_PRESS) {
            if (logKeyHandler) // Log button press
                std::println("UP pressed");
            
            tryMovePiece({0, 0, -1});
        }// Down arrow key handler
        else if (key == GLFW_KEY_DOWN && action == GLFW_PRESS) {
            if (logKeyHandler) // Log button press
                std::println("Down pressed");
            
            tryMovePiece({0, 0, 1});
        }// Left arrow key handler
        else if (key == GLFW_KEY_LEFT && action == GLFW_PRESS) {
            if (logKeyHandler) // Log button press
                std::println("Left pressed");
            
            tryMovePiece({-1, 0, 0});
        }// Right arrow key handler
        else if (key == GLFW_KEY_RIGHT && action == GLFW_PRESS) {
            if (logKeyHandler) // Log button press
                std::println("Right pressed");
            
            tryMovePiece({1, 0, 0});
        }// Space key handler
        else if (key == GLFW_KEY_SPACE && action == GLFW_PRESS) {
            if (logKeyHandler) // Log button press
                std::println("Space pressed");
            
            tryMovePiece({0, -1, 0});
        }
    } // Listeners for game over status only
    else {
        // R key handler
        if(key == GLFW_KEY_R && action == GLFW_PRESS) {
            if(logKeyHandler)
                std::println("R pressed");
            
            // Restart game
            gameBoard->clearGrid();
            *isGameOver = false;
            *restartRequested = true;
        }
    }
}

// Sets window pointer
void inputManager::setWindow(window* window) {
    mainWindow = window;
}

// Set gameboard
void inputManager::setGameBoard(board* gameBoard) {
    this->gameBoard = gameBoard;
}

// Set tetronimo active piece
void inputManager::setTetromino(tetromino* activePiece) {
    this->activePiece = activePiece;
}

// Move piece if move is valid
bool inputManager::tryMovePiece(glm::ivec3 delta) {
    tetromino preview = *activePiece;
        preview.move(delta);
        if (gameBoard->canPlaceTetromino(preview)) {
            activePiece->move(delta);
            return true;
        }
        else {
            return false;
        }
}

// Rotate piece if move is valid
bool inputManager::tryRotatePiece(std::string_view axis, std::string_view direction) {
    tetromino preview = *activePiece;
    if (axis == "x") {
        preview.rotateX(direction);
        if (gameBoard->canPlaceTetromino(preview)) {
            activePiece->rotateX(direction);
            return true;
        }
    }
    else if (axis == "y") {
        preview.rotateY(direction);
        if (gameBoard->canPlaceTetromino(preview)) {
            activePiece->rotateY(direction);
            return true;
        }
    }
    else if (axis == "z") {
        preview.rotateZ(direction);
        if (gameBoard->canPlaceTetromino(preview)) {
            activePiece->rotateZ(direction);
            return true;
        }
    }
    
    return false;
}

// Set game over status
void inputManager::setGameOver(bool* isGameOver) {
    this->isGameOver = isGameOver;
}

// Set restart request status
void inputManager::setRestartRequested(bool* restartRequested) {
        this->restartRequested = restartRequested;
}
