/*
    renderer.cpp

    Implementation file for renderer
*/

#include "renderer.hpp"
#include <print>
#include <string_view>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

/*
    Use namespace to keep code restricted to renderer.cpp
*/
namespace {

    constexpr std::string_view kVertexShaderSrc = R"(
    #version 330 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec3 aNormal;

    uniform mat4 uModel;
    uniform mat4 uView;
    uniform mat4 uProjection;

    out vec3 vNormal;

    void main() {
        vNormal = mat3(transpose(inverse(uModel))) * aNormal;
        gl_Position = uProjection * uView * uModel * vec4(aPos, 1.0);
    }
    )";

    constexpr std::string_view kFragmentShaderSrc = R"(
    #version 330 core
    in vec3 vNormal;
    uniform vec3 uColor;
    out vec4 FragColor;

    void main() {
        vec3 n = normalize(vNormal);
        vec3 lightDir = normalize(vec3(0.45, 0.8, 0.55));
        float diff = max(dot(n, lightDir), 0.25);
        FragColor = vec4(uColor * diff, 1.0);
    }
    )";

    // Position (x, y, z) and Normal (nx, ny, nz) for a unit cube [-0.5, 0.5]^3
    constexpr float kCubeVertices[] = {
        // Back (-Z)
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        // Front (+Z)
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
        0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
        // Left (-X)
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
        // Right (+X)
        0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
        0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
        0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
        0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
        0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
        0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
        // Bottom (-Y)
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
        0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
        0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
        0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
        // Top (+Y)
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
        0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
    };

    constexpr std::string_view kLineVertexShaderSrc = R"(
    #version 330 core
    layout (location = 0) in vec3 aPos;

    uniform mat4 uModel;
    uniform mat4 uView;
    uniform mat4 uProjection;

    void main() {
        gl_Position = uProjection * uView * uModel * vec4(aPos, 1.0);
    }
    )";

    constexpr std::string_view kLineFragmentShaderSrc = R"(
    #version 330 core
    uniform vec3 uColor;
    out vec4 FragColor;

    void main() {
        FragColor = vec4(uColor, 1.0);
    }
    )";

    // 12 edges (24 vertices) of a unit cube [-0.5, 0.5]^3
    constexpr float kCubeLineVertices[] = {
        // Bottom face (y = -0.5)
        -0.5f, -0.5f, -0.5f,   0.5f, -0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,   0.5f, -0.5f,  0.5f,
        0.5f, -0.5f,  0.5f,  -0.5f, -0.5f,  0.5f,
        -0.5f, -0.5f,  0.5f,  -0.5f, -0.5f, -0.5f,
        // Top face (y = +0.5)
        -0.5f,  0.5f, -0.5f,   0.5f,  0.5f, -0.5f,
        0.5f,  0.5f, -0.5f,   0.5f,  0.5f,  0.5f,
        0.5f,  0.5f,  0.5f,  -0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,  -0.5f,  0.5f, -0.5f,
        // Vertical pillars
        -0.5f, -0.5f, -0.5f,  -0.5f,  0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,   0.5f,  0.5f, -0.5f,
        0.5f, -0.5f,  0.5f,   0.5f,  0.5f,  0.5f,
        -0.5f, -0.5f,  0.5f,  -0.5f,  0.5f,  0.5f
    };
}

/*
    Constructor for renderer
*/
renderer::renderer(float cellSize)
    : cellSize(cellSize) {
        initMesh();
        initOutlineMesh();
        initShaders();
        initialized = true;
}

/*
    Destructor for renderer
*/
renderer::~renderer() {
    shutdown();
}

void renderer::initMesh() {
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kCubeVertices), kCubeVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void renderer::initOutlineMesh() {
    glGenVertexArrays(1, &lineVao);
    glGenBuffers(1, &lineVbo);

    glBindVertexArray(lineVao);
    glBindBuffer(GL_ARRAY_BUFFER, lineVbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kCubeLineVertices), kCubeLineVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}

GLuint renderer::linkProgram(GLuint vs, GLuint fs) const {
    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    GLint success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        char log[1024];
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        std::println(stderr, "ERROR: Shader program link failed:\n{}", log);
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
    return program;
}

GLuint renderer::compileShader(GLenum type, std::string_view src) const {
    GLuint shader = glCreateShader(type);
    const char* data = src.data();
    const GLint len = static_cast<GLint>(src.size());
    glShaderSource(shader, 1, &data, &len);
    glCompileShader(shader);

    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        std::println(stderr, "ERROR: Shader compilation failed:\n{}", log);
    }
    return shader;
}

void renderer::initShaders() {
    GLuint vs = compileShader(GL_VERTEX_SHADER, kVertexShaderSrc);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, kFragmentShaderSrc);
    shaderProgram = linkProgram(vs, fs);

    GLuint lineVs = compileShader(GL_VERTEX_SHADER, kLineVertexShaderSrc);
    GLuint lineFs = compileShader(GL_FRAGMENT_SHADER, kLineFragmentShaderSrc);
    lineShaderProgram = linkProgram(lineVs, lineFs);
}

void renderer::drawBlockOutline(const Block& block, const glm::vec3& boardOrigin, const glm::vec3& outlineColor) const {
    const glm::vec3 worldPos = boardOrigin + glm::vec3(block.gridPos) * cellSize;
    glm::mat4 model = glm::translate(glm::mat4(1.0f), worldPos);
    // Match block scale and nudge slightly outward so lines sit cleanly on top
    model = glm::scale(model, glm::vec3(cellSize * 0.942f));

    glUniformMatrix4fv(glGetUniformLocation(lineShaderProgram, "uModel"), 1, GL_FALSE, glm::value_ptr(model));
    glUniform3fv(glGetUniformLocation(lineShaderProgram, "uColor"), 1, glm::value_ptr(outlineColor));
    glDrawArrays(GL_LINES, 0, 24);
}

void renderer::drawBlock(const Block& block, const glm::vec3& boardOrigin) const {
    const glm::vec3 worldPos = boardOrigin + glm::vec3(block.gridPos) * cellSize;
    glm::mat4 model = glm::translate(glm::mat4(1.0f), worldPos);
    model = glm::scale(model, glm::vec3(cellSize * 0.94f));

    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "uModel"), 1, GL_FALSE, glm::value_ptr(model));
    glUniform3fv(glGetUniformLocation(shaderProgram, "uColor"), 1, glm::value_ptr(block.color));
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

void renderer::drawBoardBounds(const board& gameBoard, const glm::vec3& boardOrigin, const glm::vec3& boundsColor) const {
    const glm::vec3 extent{
        static_cast<float>(gameBoard.getWidth()) * cellSize,
        static_cast<float>(gameBoard.getHeight()) * cellSize,
        static_cast<float>(gameBoard.getDepth()) * cellSize
    };

    // Grid cell (0, 0, 0) has min corner at boardOrigin - 0.5 * cellSize and max corner at boardOrigin + extent - 0.5 * cellSize
    const glm::vec3 minCorner = boardOrigin - glm::vec3(0.5f * cellSize);
    const glm::vec3 center = minCorner + 0.5f * extent;

    glm::mat4 model = glm::translate(glm::mat4(1.0f), center);
    model = glm::scale(model, extent);

    glUniformMatrix4fv(glGetUniformLocation(lineShaderProgram, "uModel"), 1, GL_FALSE, glm::value_ptr(model));
    glUniform3fv(glGetUniformLocation(lineShaderProgram, "uColor"), 1, glm::value_ptr(boundsColor));
    glDrawArrays(GL_LINES, 0, 24);
}

/*
    Main render function
*/
void renderer::render(const board& gameBoard, const tetromino& activePiece, int width, int height) {
    if (!initialized) return;

    const int safeHeight = (height > 0) ? height : 1;
    const float aspect = static_cast<float>(width) / static_cast<float>(safeHeight);
    const glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
    const glm::mat4 view = glm::lookAt(
        glm::vec3(13.0f, 12.0f, 16.0f),
        glm::vec3(0.0f, static_cast<float>(gameBoard.getHeight()) * 0.45f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    const glm::vec3 boardOrigin{
        -static_cast<float>(gameBoard.getWidth()) * 0.5f * cellSize + 0.5f * cellSize,
        0.0f,
        -static_cast<float>(gameBoard.getDepth()) * 0.5f * cellSize + 0.5f * cellSize
    };

    glUseProgram(shaderProgram);
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "uView"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "uProjection"), 1, GL_FALSE, glm::value_ptr(projection));

    glBindVertexArray(vao);

    for (const auto& cell : gameBoard.getGrid()) {
        if (cell.has_value()) {
            drawBlock(*cell, boardOrigin);
        }
    }

    for (const Block& block : activePiece.getBlocks()) {
        drawBlock(block, boardOrigin);
    }

    glBindVertexArray(0);

    glLineWidth(2.0f);
    glUseProgram(lineShaderProgram);
    glUniformMatrix4fv(glGetUniformLocation(lineShaderProgram, "uView"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(lineShaderProgram, "uProjection"), 1, GL_FALSE, glm::value_ptr(projection));

    glBindVertexArray(lineVao);
    for (const auto& cell : gameBoard.getGrid()) {
        if (cell.has_value()) {
            drawBlockOutline(*cell, boardOrigin, glm::vec3(0.04f, 0.04f, 0.05f));
        }
    }
    for (const Block& block : activePiece.getBlocks()) {
        // Slightly brighter or crisp dark outline works well—dark outline keeps colors vibrant
        drawBlockOutline(block, boardOrigin, glm::vec3(0.05f, 0.05f, 0.07f));
    }
    glBindVertexArray(0);

    glLineWidth(2.0f);
    glUseProgram(lineShaderProgram);
    glUniformMatrix4fv(glGetUniformLocation(lineShaderProgram, "uView"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(lineShaderProgram, "uProjection"), 1, GL_FALSE, glm::value_ptr(projection));

    glBindVertexArray(lineVao);

    // Draw the 3D playfield well outline
    drawBoardBounds(gameBoard, boardOrigin, glm::vec3(0.45f, 0.55f, 0.72f));

    for (const auto& cell : gameBoard.getGrid()) {
        if (cell.has_value()) {
            drawBlockOutline(*cell, boardOrigin, glm::vec3(0.04f, 0.04f, 0.05f));
        }
    }
    for (const Block& block : activePiece.getBlocks()) {
        drawBlockOutline(block, boardOrigin, glm::vec3(0.05f, 0.05f, 0.07f));
    }

    glBindVertexArray(0);
}

void renderer::shutdown() {
    if (!initialized) return;

    if (shaderProgram != 0) {
        glDeleteProgram(shaderProgram);
        shaderProgram = 0;
    }
    if (vbo != 0) {
        glDeleteBuffers(1, &vbo);
        vbo = 0;
    }
    if (vao != 0) {
        glDeleteVertexArrays(1, &vao);
        vao = 0;
    }
    if (lineShaderProgram != 0) {
        glDeleteProgram(lineShaderProgram);
        lineShaderProgram = 0;
    }
    if (lineVbo != 0) {
        glDeleteBuffers(1, &lineVbo);
        lineVbo = 0;
    }
    if (lineVao != 0) {
        glDeleteVertexArrays(1, &lineVao);
        lineVao = 0;
    }
    initialized = false;
}
