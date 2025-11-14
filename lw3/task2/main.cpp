#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <memory>
#include <iostream>
#include <cmath>


class Primitive {
protected:
    float r, g, b;
public:
    Primitive(float r, float g, float b) : r(r), g(g), b(b) {}
    virtual void draw() const = 0;
    virtual ~Primitive() = default;
};

class Circle : public Primitive {
    float cx, cy, radius;
public:
    Circle(float cx, float cy, float radius, float r, float g, float b)
            : Primitive(r, g, b), cx(cx), cy(cy), radius(radius) {}

    void draw() const override {
        glColor3f(r, g, b);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= 360; i += 10) {
            float angle = i * 3.14159f / 180.0f;
            glVertex2f(cx + cos(angle) * radius, cy + sin(angle) * radius);
        }
        glEnd();
    }
};

class Rectangle : public Primitive {
    float x, y, width, height;
public:
    Rectangle(float x, float y, float w, float h, float r, float g, float b)
            : Primitive(r, g, b), x(x), y(y), width(w), height(h) {}

    void draw() const override {
        glColor3f(r, g, b);
        glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + width, y);
        glVertex2f(x + width, y + height);
        glVertex2f(x, y + height);
        glEnd();
    }
};

class Character {
    float x, y, scale;
    float body_r, body_g, body_b;
    std::vector<std::shared_ptr<Primitive>> parts;

public:
    Character(float x, float y, float scale, float r, float g, float b)
            : x(x), y(y), scale(scale), body_r(r), body_g(g), body_b(b) {

        // Тело
        parts.push_back(std::make_shared<Circle>(x, y, 0.4f * scale, body_r, body_g, body_b));

        // Уши
        parts.push_back(std::make_shared<Circle>(x - 0.15f * scale, y + 0.35f * scale, 0.15f * scale, body_r, body_g, body_b));
        parts.push_back(std::make_shared<Circle>(x + 0.15f * scale, y + 0.35f * scale, 0.15f * scale, body_r, body_g, body_b));

        // Глаза
        parts.push_back(std::make_shared<Circle>(x - 0.08f * scale, y + 0.1f * scale, 0.08f * scale, 1.0f, 1.0f, 1.0f));
        parts.push_back(std::make_shared<Circle>(x + 0.08f * scale, y + 0.1f * scale, 0.08f * scale, 1.0f, 1.0f, 1.0f));
        parts.push_back(std::make_shared<Circle>(x - 0.05f * scale, y + 0.12f * scale, 0.03f * scale, 0.0f, 0.0f, 0.0f));
        parts.push_back(std::make_shared<Circle>(x + 0.05f * scale, y + 0.12f * scale, 0.03f * scale, 0.0f, 0.0f, 0.0f));

        // Нос
        parts.push_back(std::make_shared<Circle>(x, y + 0.05f * scale, 0.04f * scale, 1.0f, 0.2f, 0.2f));

        // Рот и зубы
        parts.push_back(std::make_shared<Rectangle>(x - 0.07f * scale, y - 0.05f * scale, 0.14f * scale, 0.02f * scale, 0.0f, 0.0f, 0.0f));
        parts.push_back(std::make_shared<Rectangle>(x - 0.04f * scale, y - 0.1f * scale, 0.03f * scale, 0.05f * scale, 1.0f, 1.0f, 1.0f));
        parts.push_back(std::make_shared<Rectangle>(x + 0.01f * scale, y - 0.1f * scale, 0.03f * scale, 0.05f * scale, 1.0f, 1.0f, 1.0f));

        // Руки
        parts.push_back(std::make_shared<Circle>(x - 0.35f * scale, y - 0.05f * scale, 0.08f * scale, body_r, body_g, body_b));
        parts.push_back(std::make_shared<Circle>(x + 0.35f * scale, y - 0.05f * scale, 0.08f * scale, body_r, body_g, body_b));

        // Ноги
        parts.push_back(std::make_shared<Circle>(x - 0.15f * scale, y - 0.4f * scale, 0.1f * scale, body_r, body_g, body_b));
        parts.push_back(std::make_shared<Circle>(x + 0.15f * scale, y - 0.4f * scale, 0.1f * scale, body_r, body_g, body_b));
    }

    void draw() const {
        for (const auto& part : parts)
            part->draw();
    }
};

class Scene {
    std::vector<std::shared_ptr<Character>> characters;
public:
    void add(const std::shared_ptr<Character>& character) {
        characters.push_back(character);
    }
    void draw() const {
        for (const auto& character : characters)
            character->draw();
    }
};

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
    float aspect = (float)width / (float)height;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (aspect >= 1.0f) {
        glOrtho(-aspect, aspect, -1.0, 1.0, -1.0, 1.0);
    } else {
        glOrtho(-1.0, 1.0, -1.0 / aspect, 1.0 / aspect, -1.0, 1.0);
    }
    glMatrixMode(GL_MODELVIEW);
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Ошибка инициализации GLFW" << std::endl;
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(800, 800, "OpenGL 2D Renderer", nullptr, nullptr);
    if (!window) {
        std::cerr << "Ошибка создания окна" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glewInit();
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    Scene scene;

    scene.add(std::make_shared<Character>( 0.0f, 0.0f, 1.0f, 0.2f, 0.6f, 0.9f));

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);
        scene.draw();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
