#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct AppState
{
    float morphT = 0.0f;
    float morphDirection = 1.0f;

    float camAngleX = 0.0f;
    float camAngleY = 0.0f;
    double lastX = 0.0;
    double lastY = 0.0;
    bool firstMouse = true;
    bool isMousePressed = false;
};

constexpr int GRID_SIZE = 100;
constexpr float MOUSE_SENSITIVITY = 0.003f;

void MouseCallback(GLFWwindow* window, double xpos, double ypos)
{
    AppState* state = static_cast<AppState*>(glfwGetWindowUserPointer(window));
    if (!state->isMousePressed) return;

    float dx = float(xpos - state->lastX);
    float dy = float(ypos - state->lastY);

    state->lastX = xpos;
    state->lastY = ypos;

    state->camAngleX -= dx * MOUSE_SENSITIVITY;
    state->camAngleY -= dy * MOUSE_SENSITIVITY;

    const float pitchLimit = glm::radians(89.0f);
    state->camAngleY = glm::clamp(state->camAngleY, -pitchLimit, pitchLimit);
}

void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
    AppState* state = static_cast<AppState*>(glfwGetWindowUserPointer(window));
    if (button == GLFW_MOUSE_BUTTON_LEFT)
    {
        if (action == GLFW_PRESS) {
            state->isMousePressed = true;
            double xpos, ypos;
            glfwGetCursorPos(window, &xpos, &ypos);
            state->lastX = xpos;
            state->lastY = ypos;
        }
        else if (action == GLFW_RELEASE)
        {
            state->isMousePressed = false;
        }
    }
}

GLuint CreateShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    return shader;
}

const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec2 aPos;

uniform float uMorph;
uniform mat4 uMVP;

void main() {
    float x = aPos.x;
    float y = aPos.y;
    float zStart = x * x + y * y;
    float zEnd   = x * x - y * y;
    float z = mix(zStart, zEnd, uMorph);
    gl_Position = uMVP * vec4(x, y, z, 1.0);
}
)";

const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;
void main() {
    FragColor = vec4(0.2, 1.0, 0.2, 1.0);
}
)";

void GenerateGrid(std::vector<float>& vertices, std::vector<unsigned int>& indices)
{
    const float extent = 2.0f;
    for (int j = 0; j <= GRID_SIZE; j++)
    {
        for (int i = 0; i <= GRID_SIZE; i++)
        {
            float x = extent * (i / (float)GRID_SIZE - 0.5f);
            float y = extent * (j / (float)GRID_SIZE - 0.5f);
            vertices.push_back(x);
            vertices.push_back(y);
        }
    }
    for (int j = 0; j < GRID_SIZE; j++)
    {
        for (int i = 0; i < GRID_SIZE; i++)
        {
            int row1 = j * (GRID_SIZE + 1);
            int row2 = (j + 1) * (GRID_SIZE + 1);
            indices.push_back(row1 + i);
            indices.push_back(row1 + i + 1);
            indices.push_back(row1 + i + 1);
            indices.push_back(row2 + i + 1);
            indices.push_back(row2 + i + 1);
            indices.push_back(row2 + i);
            indices.push_back(row2 + i);
            indices.push_back(row1 + i);
        }
    }
}

glm::mat4 GetMVP(const AppState& state)
{
    const float camDistance = 5.0f;
    glm::vec3 eye = glm::vec3(
            camDistance * cos(state.camAngleY) * sin(state.camAngleX),
            camDistance * sin(state.camAngleY),
            camDistance * cos(state.camAngleY) * cos(state.camAngleX)
    );
    glm::mat4 view = glm::lookAt(eye, glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
    glm::mat4 proj = glm::perspective(glm::radians(45.0f), 4.f / 3.f, 0.1f, 100.0f);
    return proj * view;
}

int main()
{
    if (!glfwInit()) return -1;

    GLFWwindow* window = glfwCreateWindow(800, 600, "Morphing Surface", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    AppState state;
    glfwSetWindowUserPointer(window, &state);

    glfwMakeContextCurrent(window);
    glewInit();

    glfwSetCursorPosCallback(window, MouseCallback);
    glfwSetMouseButtonCallback(window, MouseButtonCallback);

    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    GenerateGrid(vertices, indices);

    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    GLuint vs = CreateShader(GL_VERTEX_SHADER, vertexShaderSource);
    GLuint fs = CreateShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vs);
    glAttachShader(shaderProgram, fs);
    glLinkProgram(shaderProgram);
    glUseProgram(shaderProgram);

    GLuint morphLoc = glGetUniformLocation(shaderProgram, "uMorph");
    GLuint mvpLoc = glGetUniformLocation(shaderProgram, "uMVP");

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        state.morphT += state.morphDirection * 0.0005f;
        if (state.morphT >= 1.0f || state.morphT <= 0.0f)
            state.morphDirection *= -1.0f;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);

        glm::mat4 mvp = GetMVP(state);
        glUniform1f(morphLoc, state.morphT);
        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, &mvp[0][0]);

        glBindVertexArray(VAO);
        glDrawElements(GL_LINES, indices.size(), GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
}
