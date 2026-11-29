/*
    board.hpp

    Include file for board
*/

#pragma once
#include "tetromino.hpp"
#include <glm/glm.hpp>
#include <vector>
#include <optional>

class board{
    public:
        /*
            Constructor for board class

            Takes board dimensions as inputs
        */
        board(int width, int height, int depth);

        /*
            Returns board width
        */
        int getWidth() const;

        /*
            Returns board height
        */
        int getHeight() const;

        /*
            Returns board depth
        */
        int getDepth() const;

        /*
            Check if a position is in bounds

            returns true or false
        */
        bool isInsideBounds(glm::ivec3 pos) const;

        /*
            Check if a cell is occupied

            returns true or false
        */
        bool isCellOccupied(glm::ivec3 pos) const;

        /*
            Check if a position is free

            returns true or false
        */
        bool isPositionFree(glm::ivec3 pos) const;

        /*
            Check if a tetromino will fit within board

            returns true or false
        */
        bool canPlaceTetromino(const tetromino& piece) const;

        /*
            Locks tetromino piece's place on board
        */
        void lockTetromino(const tetromino& piece);

        /*
            Checks if horizontal plane is full

            returns true or false
        */
        bool isPlaneFull(int y) const;

        /*
            Clears full planes
        */
        int clearFullPlanes();

        /*
            Accessor for grid of placed blocks
        */
        const std::vector<std::optional<Block>>& getGrid() const;

        /*
            Clears entire game board grid
        */
        void clearGrid();

    private:
        /*
            Stores grid of placed blocks
        */
        std::vector<std::optional<Block>> grid;

        /*
            Stores board dimensions
        */
        int width;
        int height;
        int depth;

        /*
            Clears plane of blocks
        */
        void clearPlane(int y);

        /*
            Converts coordinate to index in grid vector
        */
        size_t toIndex(int x, int y, int z) const;
};
