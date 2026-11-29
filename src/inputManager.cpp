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
    // ESC key handler
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        mainWindow->setShouldClose(true);
        if (logKeyHandler) // Log button press
            std::println("ESC pressed");
    }// W key handler
    else if (key == GLFW_KEY_W && action == GLFW_PRESS) {
        if (logKeyHandler) // Log button press
            std::println("W pressed");

        activePiece->rotateX("Clockwise");
    }// S key handler
    else if (key == GLFW_KEY_S && action == GLFW_PRESS) {
        if (logKeyHandler) // Log button press
            std::println("S pressed");
        
        activePiece->rotateX("CounterClockwise");
    }// A key handler
    else if (key == GLFW_KEY_A && action == GLFW_PRESS) {
        if (logKeyHandler) // Log button press
            std::println("A pressed");
        
        activePiece->rotateZ("CounterClockwise");
    }// D key handler
    else if (key == GLFW_KEY_D && action == GLFW_PRESS) {
        if (logKeyHandler) // Log button press
            std::println("D pressed");
        
        activePiece->rotateZ("Clockwise");
    }// Q key handler
    else if (key == GLFW_KEY_Q && action == GLFW_PRESS) {
        if (logKeyHandler) // Log button press
            std::println("Q pressed");
        
        activePiece->rotateY("CounterClockwise");
    }// E key handler
    else if (key == GLFW_KEY_E && action == GLFW_PRESS) {
        if (logKeyHandler) // Log button press
            std::println("E pressed");
        
        activePiece->rotateY("Clockwise");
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
