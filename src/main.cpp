/*
    main.cpp

    Main file for Computer Graphics Project
*/

#define GLFW_INCLUDE_NONE
#include "inputManager.hpp"
#include "window.hpp"
#include "tetromino.hpp"
#include "board.hpp"
#include "renderer.hpp"
#include <iostream>
#include <random>
#include <print>

int randomInt1To3() {
    static std::mt19937 rng{std::random_device{}()};
    static std::uniform_int_distribution<int> dist{1, 3};
    return dist(rng);
}

std::string getRandomShapeName() {
    int shape = randomInt1To3();
    std::string shapeName = "";
    switch (shape) {
        case 1:
            shapeName = "I";
            break;
        case 2:
            shapeName = "T";
            break;
        case 3:
            shapeName = "L";
            break;
    }

    return shapeName;
}

int calculateScore(int rowsCleared) {
    if (rowsCleared == 1) {
        return 1;
    }
    else if (rowsCleared == 2) {
        return 3;
    }
    else if (rowsCleared == 3) {
        return 5;
    }
    else if (rowsCleared == 4) {
        return 8;
    }

    return rowsCleared;
}

int main() {
    // Initialize project
    window window(800, 800, "Computer Graphics Project SCORE: 0");
    inputManager input;
    board gameBoard(6, 12, 6);
    tetromino activePiece(getRandomShapeName());
    renderer gameRenderer(1.0f);
    bool isGameOver = false;
    bool restartRequested = false;

    window.setInputManager(&input);
    input.setWindow(&window);
    input.setGameBoard(&gameBoard);
    input.setTetromino(&activePiece);
    input.setGameOver(&isGameOver); 
    input.setRestartRequested(&restartRequested);  

    // Start project loop
    double lastFrameTime = glfwGetTime();
    double fallTimer = 0.0;
    const double fallInterval = 2.5;
    int score = 0;
    glClearColor(0.12f, 0.14f, 0.20f, 1.0f);
    while (!window.shouldClose()) { // Runs till window is told to close
        const double currentFrameTime = glfwGetTime();
        const double deltaTime = currentFrameTime - lastFrameTime;
        lastFrameTime = currentFrameTime;

        if (restartRequested) {
            fallTimer = 0.0;
            score = 0;
            std::string title = "Computer Graphics Project SCORE: " + std::to_string(score);
            window.setWindowTitle(title);
            activePiece = tetromino(getRandomShapeName());
            input.setTetromino(&activePiece);
            restartRequested = false;
        }

        if (!isGameOver) {
            fallTimer += deltaTime;
            if (fallTimer >= fallInterval) {
                fallTimer -= fallInterval;

                tetromino preview = activePiece;
                preview.move({0, -1, 0});
                if (gameBoard.canPlaceTetromino(preview)) {
                    activePiece.move({0, -1, 0});
                }
                else {
                    gameBoard.lockTetromino(activePiece);
                    int rowsCleared = 0;
                    rowsCleared += gameBoard.clearFullPlanes();
                    score += calculateScore(rowsCleared);
                    tetromino nextPiece(getRandomShapeName());
                    if (!gameBoard.canPlaceTetromino(nextPiece)) {
                        isGameOver = true;
                        std::println("GAME OVER:: Unable to spawn next piece.");
                        window.setWindowTitle("Computer Graphics Project - GAME OVER 'R' to restart");
                    }
                    else {
                        activePiece = nextPiece;
                        input.setTetromino(&activePiece);
                        if (rowsCleared > 0) {
                            std::println("SCORE: {}", score);
                            std::string title = "Computer Graphics Project SCORE: " + std::to_string(score);
                            window.setWindowTitle(title);
                        }
                    }
                }
            }
        }

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        gameRenderer.render(gameBoard, activePiece, window.getWidth(), window.getHeight());
        window.swapBuffers();
        glfwPollEvents(); // Process input events
    }

    // Close glfw and renderer before ending program
    gameRenderer.shutdown();
    glfwTerminate();
    return 0;
}
