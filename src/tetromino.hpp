/*
    tetromino.hpp

    Include file for tetromino
*/

#pragma once
#include <string>
#include <vector>
#include <glm/glm.hpp>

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

    private:
        // Holds shape type
        std::string shape;

        // Holds block data
        std::vector<glm::ivec3> blocks;

        /*
            Initialize shape

            Helper method to extract logic from constructor
        */
        void initializeShape(std::string shape);
};
