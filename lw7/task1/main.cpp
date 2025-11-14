#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <iostream>
#include <vector>


const char* vertexShaderSource = R"(
#version 120
attribute float x;
void main() {
    float y = (x == 0.0) ? 1.0 : sin(x) / x;
    gl_Position = vec4(x / 10.0, y, 0.0, 1.0);
}
)";

const char* fragmentShaderSource = R"(
#version 120
void main() {
    gl_FragColor = vec4(0.2, 0.8, 1.0, 1.0);
}
)";


GLuint CompileShader(GLenum type, const char* src)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char log[512];
        glGetShaderInfoLog(shader, 512, nullptr, log);
        std::cerr << "Ошибка компиляции шейдера:\n" << log << std::endl;
    }
    return shader;
}

int main()
{
    if (!glfwInit())
    {
        std::cerr << "Ошибка инициализации GLFW\n";
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(800, 600, "Sync", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Ошибка создания окна\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glewInit();

    GLuint vs = CompileShader(GL_VERTEX_SHADER, vertexShaderSource);
    GLuint fs = CompileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vs);
    glAttachShader(shaderProgram, fs);
    glLinkProgram(shaderProgram);
    glUseProgram(shaderProgram);

    std::vector<float> xValues;
    int segments = 500;
    for (int i = 0; i <= segments; i++)
    {
        float x = -10.0f + 20.0f * i / segments;
        xValues.push_back(x);
    }

    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, xValues.size() * sizeof(float), xValues.data(), GL_STATIC_DRAW);

    GLint attrX = glGetAttribLocation(shaderProgram, "x");
    glEnableVertexAttribArray(attrX);
    glVertexAttribPointer(attrX, 1, GL_FLOAT, GL_FALSE, 0, nullptr);

    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT);

        glDrawArrays(GL_LINE_STRIP, 0, xValues.size());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteBuffers(1, &vbo);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}
