/*
    board.cpp

    Implementation file for board
*/

#include "board.hpp"
#include <print>
#include <algorithm>

/*
    Constructor for board class

    Takes board dimensions as inputs
*/
board::board(int width, int height, int depth)
    : width(width), height(height), depth(depth) {
        // Check for valid dimensions
        if (width <= 0 || height <= 0 || depth <= 0) {
            std::println(stderr, "ERROR: Invalid board dimensions detected ({}, {}, {}). Default of 1 will be used in place of invalid values.", width, height, depth);
            this->width = std::max(1, width);
            this->height = std::max(1, height);
            this->depth = std::max(1, depth);
        }
        
        // Initialize grid
        const size_t totalCells = static_cast<size_t>(this->width) * static_cast<size_t>(this->height) * static_cast<size_t>(this->depth);
        grid.assign(totalCells, std::nullopt);
}

/*
    Returns board width
*/
int board::getWidth() const {
    return width;
}

/*
    Returns board height
*/
int board::getHeight() const {
    return height;
}

/*
    Returns board depth
*/
int board::getDepth() const {
    return depth;
}

/*
    Check if a position is in bounds

    returns true or false
*/
bool board::isInsideBounds(glm::ivec3 pos) const {
    // Confirm positive coordinates within boundary
    if(pos.x >= 0 && pos.x < width && pos.y >= 0 && pos.y < height && pos.z >= 0 && pos.z < depth) {
        return true;
    } else {
        return false;
    }
}

/*
    Check if a cell is occupied

    returns true or false
*/
bool board::isCellOccupied(glm::ivec3 pos) const {
    // Defaults to true for invalid position
    if (!isInsideBounds(pos)) {
        return true;
    }

    size_t cellNumber = toIndex(pos.x, pos.y, pos.z);
    return grid[cellNumber].has_value();
}

/*
    Check if a position is free

    returns true or false
*/
bool board::isPositionFree(glm::ivec3 pos) const {
    size_t cellNumber = toIndex(pos.x, pos.y, pos.z);

    // Check if in bounds and grid position not in use
    if (isInsideBounds(pos) && !grid[cellNumber].has_value()) {
        return true;
    } else {
        return false;
    }
}

/*
    Check if a tetromino will fit within board

    returns true or false
*/
bool board::canPlaceTetromino(const tetromino& piece) const {
    // Check each block inside tetromino for free position
    for (const Block& block : piece.getBlocks()) {
        if (!isPositionFree(block.gridPos)) {
            // Return false if any individual block is not in a free position
            return false;
        }
    }

    return true;
}

/*
    Locks tetromino piece's place on board
*/
void board::lockTetromino(const tetromino& piece) {
    for (const Block& block : piece.getBlocks()) {
        if (isInsideBounds(block.gridPos)) {
            size_t cellNumber = toIndex(block.gridPos.x, block.gridPos.y, block.gridPos.z);
            grid[cellNumber] = block;
        }
    }
}

/*
    Checks if horizontal plane is full

    returns true or false
*/
bool board::isPlaneFull(int y) const {
    // Check for valid y position
    if (y < 0 || y >= height) {
        return false;
    }

    // Iterate through plane and check for grid values
    for (int x = 0; x < width; x++) {
        for (int z = 0; z < depth; z++) {
            if (!grid[toIndex(x,y,z)].has_value()) {
                // Return false when any unfilled position is found
                return false;
            }
        }
    }

    return true;
}

/*
    Clears plane and shifts those above down
*/
void board::clearPlane(int y) {
    // Move down planes above the specified plane down
    for (int row = y; row < height - 1; row++) {
        for (int x = 0; x < width; x++) {
            for (int z = 0; z < depth; z++) {
                // Set block value to the block above
                std::optional<Block>& destination = grid[toIndex(x, row, z)];
                std::optional<Block>& source = grid[toIndex(x, row + 1, z)];
                destination = source;

                // Correct block's y value after move
                if (destination.has_value()) {
                    destination->gridPos.y = row;
                }
            }
        }
    }

    // Clear the top plane
    for (int x = 0; x < width; x++) {
        for (int z = 0; z < depth; z++) {
            grid[toIndex(x, height - 1, z)].reset();
        }
    }
}

/*
    Clears full planes
*/
int board::clearFullPlanes() {
    int numberCleared = 0;
    int y = 0;

    // Iterate through planes and clear full planes
    while (y < height) {
        if (isPlaneFull(y)) {
            clearPlane(y);
            numberCleared++;
        } else {
            // Only increments when no clears to avoid missing planes
            y++;
        }
    }

    return numberCleared;
}

/*
    Accessor for grid of placed blocks
*/
const std::vector<std::optional<Block>>& board::getGrid() const {
    return grid;
}

size_t board::toIndex(int x, int y, int z) const {
    return static_cast<size_t>(x) + static_cast<size_t>(width) * (static_cast<size_t>(z) + static_cast<size_t>(depth) * static_cast<size_t>(y));
}

/*
    Clears entire game board grid
*/
void board::clearGrid() {
    for (int i = height - 1; i >= 0; i--) {
        clearPlane(i);
    }
}
