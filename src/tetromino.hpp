/*
    tetromino.hpp

    Include file for tetromino
*/

#pragma once
#include <string>
#include <vector>
#include <glm/glm.hpp>

/*
    Block structure to define pieces of full tetromino shapes
*/
struct Block {
    glm::ivec3 gridPos {0, 0 ,0};
    glm::vec3 color {1.0f, 1.0f, 1.0f};
};

class tetromino {
    public:
        // Constructor
        tetromino(std::string shape);
        
        // Returns shape type
        const std::string& getShape() const;

        /*
            Rotates shape in X direction

            direction allows "Clockwise" and "CounterClockwise"
        */
        void rotateX(std::string_view direction);

        /*
            Rotates shape in Y direction

            direction allows "Clockwise" and "CounterClockwise"
        */
        void rotateY(std::string_view direction);

        /*
            Rotates shape in Z direction

            direction allows "Clockwise" and "CounterClockwise"
        */
        void rotateZ(std::string_view direction);

        /*
            Moves tetromino shape

            delta takes a 3D integer vector to translate each block making the shape
        */
        void move(glm::ivec3 delta);

        /*
            Returns blocks vector
        */
        const std::vector<Block>& getBlocks() const;

    private:
        // Holds shape type
        std::string shape;

        // Holds block data
        std::vector<Block> blocks;

        /*
            Initialize shape

            Helper method to extract logic from constructor
        */
        void initializeShape(std::string shape);
};
