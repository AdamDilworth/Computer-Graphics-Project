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
    glm::ivec3 startPosition = {3, 10, 3};
    glm::vec3 pieceColor {1.0f};

    if (shape == "I") { // I shaped block
        offsets = { {0, 0, 0}, {-1, 0, 0}, {1, 0, 0}, {2, 0, 0} };
        pieceColor = {0.0f, 0.9f, 0.9f};
        startPosition.y ++;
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
    // Check if blocks is empty
    if (blocks.empty()) {
        std::println(stderr, "ERROR: Unable to rotateX, blocks is empty");
        return;
    }

    // Check for valid direction
    const bool isClockwise = (direction == "Clockwise");
    const bool isCounterClockwise = (direction == "CounterClockwise");
    if (!isClockwise && !isCounterClockwise) {
        std::println(stderr, "ERROR: Invalid rotation direction '{}'.", direction);
        return;
    }

    const glm::ivec3 pivot = blocks[0].gridPos;

    for (Block& block : blocks) {
        const glm::ivec3 rel = block.gridPos - pivot;
        const int newY = isCounterClockwise ? -rel.z : rel.z;
        const int newZ = isCounterClockwise ? rel.y : -rel.y;

        block.gridPos = {
            pivot.x + rel.x,
            pivot.y + newY,
            pivot.z + newZ
        };
    }
}

/*
    Rotates shape in Y direction

    direction allows "Clockwise" and "CounterClockwise"
*/
void tetromino::rotateY(std::string_view direction) {
    // Check if blocks is empty
    if (blocks.empty()) {
        std::println(stderr, "ERROR: Unable to rotateY, blocks is empty");
        return;
    }

    // Check for valid direction
    const bool isClockwise = (direction == "Clockwise");
    const bool isCounterClockwise = (direction == "CounterClockwise");
    if (!isClockwise && !isCounterClockwise) {
        std::println(stderr, "ERROR: Invalid rotation direction '{}'.", direction);
        return;
    }

    const glm::ivec3 pivot = blocks[0].gridPos;

    for (Block& block : blocks) {
        const glm::ivec3 rel = block.gridPos - pivot;
        const int newX = isCounterClockwise ? rel.z : -rel.z;
        const int newZ = isCounterClockwise ? -rel.x : rel.x;

        block.gridPos = {
            pivot.x + newX,
            pivot.y + rel.y,
            pivot.z + newZ
        };
    }
}

/*
    Rotates shape in Z direction

    direction allows "Clockwise" and "CounterClockwise"
*/
void tetromino::rotateZ(std::string_view direction) {
    // Check if blocks is empty
    if (blocks.empty()) {
        std::println(stderr, "ERROR: Unable to rotateZ, blocks is empty");
        return;
    }

    // Check for valid direction
    const bool isClockwise = (direction == "Clockwise");
    const bool isCounterClockwise = (direction == "CounterClockwise");
    if (!isClockwise && !isCounterClockwise) {
        std::println(stderr, "ERROR: Invalid rotation direction '{}'.", direction);
        return;
    }

    const glm::ivec3 pivot = blocks[0].gridPos;

    for (Block& block : blocks) {
        const glm::ivec3 rel = block.gridPos - pivot;
        const int newX = isCounterClockwise ? -rel.y : rel.y;
        const int newY = isCounterClockwise ? rel.x : -rel.x;

        block.gridPos = {
            pivot.x + newX,
            pivot.y + newY,
            pivot.z + rel.z
        };
    }
}

/*
    Moves tetromino shape

    delta takes a 3D integer vector to translate each block making the shape
*/
void tetromino::move(glm::ivec3 delta) {
    // Check if blocks is empty
    if (blocks.empty()) {
        std::println(stderr, "ERROR: Unable to move, blocks is empty");
        return;
    }

    // Changes position of each block by delta
    for (Block& block : blocks) {
        block.gridPos += delta;
    }
}

/*
    Returns blocks vector
*/
const std::vector<Block>& tetromino::getBlocks() const {
    return blocks;
}
