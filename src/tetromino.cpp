/*
    tetromino.cpp

    Implementation file for tetromino
*/

#include "tetromino.hpp"
#include <print>

// Constructor
tetromino::tetromino(std::string shape)
    : shape(shape) {
    initializeShape(shape);
}

/*
    Initialize shape

    Helper method to extract logic from constructor
*/
void tetromino::initializeShape(std::string shape){
    blocks.clear();

    std::vector<glm::ivec3> offsets;
    glm::ivec3 startPosition = {0, 0, 0};
    glm::vec3 pieceColor {1.0f};

    if (shape == "I") { // I shaped block
        offsets = { {0, 0, 0}, {-1, 0, 0}, {1, 0, 0}, {2, 0, 0} };
        pieceColor = {0.0f, 0.9f, 0.9f};
    } else if (shape == "T") { // T shaped block
        offsets = { {0, 0, 0}, {-1, 0, 0}, {1, 0, 0}, {0, 1, 0} };
        pieceColor = {0.7f, 0.2f, 0.9f};
    } else if (shape == "L") { // L shaped block
        offsets = { {0, 0, 0}, {-1, 0, 0}, {1, 0, 0}, {1, 1, 0} };
        pieceColor = {1.0f, 0.55f, 0.0f};
    } else { // Invalid shape
        std::println(stderr, "Warning: Unknown shape '{}', using single block.", shape);
        this->shape = "Single";
        offsets = { {0, 0, 0} };
        pieceColor = {0.8f, 0.8f, 0.8f};
    }

    blocks.reserve(offsets.size());
    for (const auto& off : offsets) {
        blocks.push_back(Block{ startPosition + off, pieceColor });
    }
}

/*
    Returns shape
*/
const std::string& tetromino::getShape() const{
    return shape;
}

/*
    Rotates shape in X direction

    direction allows "Clockwise" and "CounterClockwise"
*/
void tetromino::rotateX(std::string_view direction) {

}

/*
    Rotates shape in Y direction

    direction allows "Clockwise" and "CounterClockwise"
*/
void tetromino::rotateY(std::string_view direction) {

}

/*
    Rotates shape in Z direction

    direction allows "Clockwise" and "CounterClockwise"
*/
void tetromino::rotateZ(std::string_view direction) {

}
