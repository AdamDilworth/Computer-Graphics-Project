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

int main() {
    // Initialize project
    window window(800, 800, "Computer Graphics Project");
    inputManager input;
    board gameBoard(8, 12, 8);
    tetromino activePiece("L");
    renderer gameRenderer(1.0f);
    

    window.setInputManager(&input);
    input.setWindow(&window);
    input.setGameBoard(&gameBoard);
    input.setTetromino(&activePiece);
    activePiece.move({4, 10, 4});
    

    // Start project loop
    double lastFrameTime = glfwGetTime();
    double fallTimer = 0.0;
    const double fallInterval = 2.5;
    glClearColor(0.12f, 0.14f, 0.20f, 1.0f);
    while (!window.shouldClose()) { // Runs till window is told to close
        const double currentFrameTime = glfwGetTime();
        const double deltaTime = currentFrameTime - lastFrameTime;
        lastFrameTime = currentFrameTime;

        fallTimer += deltaTime;
        if (fallTimer >= fallInterval) {
            fallTimer -= fallInterval;

            tetromino preview = activePiece;
            preview.move({0, -1, 0});
            if (gameBoard.canPlaceTetromino(preview)) {
                activePiece.move({0, -1, 0});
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
