/*
    renderer.hpp

    Include file for renderer
*/

#pragma once
#include "board.hpp"
#include "tetromino.hpp"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string_view>

class renderer {
    public:
        /*
            Constructor for renderer
        */
        explicit renderer(float cellSize = 1.0f);

        /*
            Deconstructor for renderer
        */
        ~renderer();

        /*
            Prevent copying renderer
        */
        renderer(const renderer&) = delete;
        renderer& operator=(const renderer&) = delete;

        /*
            Main render function
        */
        void render(const board& gameBoard, const tetromino& activePiece, int width, int height);

        /*
            Shutdown renderer
        */
        void shutdown();

    private:
        float cellSize = 1.0f;
        GLuint vao = 0;
        GLuint vbo = 0;
        GLuint shaderProgram = 0;
        bool initialized = false;

        void initMesh();
        void initShaders();
        GLuint compileShader(GLenum type, std::string_view src) const;
        void drawBlock(const Block& block, const glm::vec3& boardOrigin) const;
};
