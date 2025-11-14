#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>

struct CameraSettings {
    float fov = 45.0f;
    float distance = 3.0f;
    float angleX = 0.0f;
    float angleY = 0.0f;
    bool rotating = false;
    double lastX, lastY;
};

const GLfloat vertices[] = {
        0.0f,  1.0f,  0.0f,  -1.0f,  0.0f,  0.0f,  0.0f,  0.0f,  1.0f,
        1.0f,  0.0f,  0.0f,  0.0f,  0.0f, -1.0f,  0.0f, -1.0f,  0.0f
};

const GLuint indices[] = {
        0, 1, 2, 0, 2, 3, 0, 3, 4, 0, 4, 1,
        5, 2, 1, 5, 3, 2, 5, 4, 3, 5, 1, 4
};

const GLfloat colors[] = {
        1.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f,
        1.0f, 1.0f, 0.0f,  1.0f, 0.0f, 1.0f,  0.0f, 1.0f, 1.0f,
        0.5f, 0.5f, 0.5f,  1.0f, 0.5f, 0.0f
};

void DrawOctahedron()
{
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < 8; i++)
    {
        glColor3fv(&colors[i * 3]);
        for (int j = 0; j < 3; j++)
        {
            glVertex3fv(&vertices[indices[i * 3 + j] * 3]);
        }
    }
    glEnd();
}

void FramebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    CameraSettings* camera = static_cast<CameraSettings*>(glfwGetWindowUserPointer(window));
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(camera->fov, (double)width / (double)height, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset)
{
    CameraSettings* camera = static_cast<CameraSettings*>(glfwGetWindowUserPointer(window));
    camera->fov -= yoffset * 2.0f;
    if (camera->fov < 20.0f) camera->fov = 20.0f;
    if (camera->fov > 120.0f) camera->fov = 120.0f;
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    FramebufferSizeCallback(window, width, height);
}

void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
    CameraSettings* camera = static_cast<CameraSettings*>(glfwGetWindowUserPointer(window));
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            camera->rotating = true;
            glfwGetCursorPos(window, &camera->lastX, &camera->lastY);
        } else if (action == GLFW_RELEASE) {
            camera->rotating = false;
        }
    }
}

void CursorPosCallback(GLFWwindow* window, double xpos, double ypos)
{
    CameraSettings* camera = static_cast<CameraSettings*>(glfwGetWindowUserPointer(window));
    if (camera->rotating) {
        float dx = static_cast<float>(xpos - camera->lastX);
        float dy = static_cast<float>(ypos - camera->lastY);
        camera->angleX += dx * 0.5f;
        camera->angleY += dy * 0.5f;
        camera->lastX = xpos;
        camera->lastY = ypos;
    }
}

int main()
{
    if (!glfwInit())
    {
        std::cerr << "Ошибка инициализации GLFW" << std::endl;
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(800, 600, "Octahedron", NULL, NULL);
    if (!window)
    {
        std::cerr << "Ошибка создания окна" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glewInit();

    CameraSettings camera;
    glfwSetWindowUserPointer(window, &camera);
    glfwSetFramebufferSizeCallback(window, FramebufferSizeCallback);
    glfwSetScrollCallback(window, ScrollCallback);
    glfwSetMouseButtonCallback(window, MouseButtonCallback);
    glfwSetCursorPosCallback(window, CursorPosCallback);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    FramebufferSizeCallback(window, width, height);

    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        //улчшить вращение
        float radX = camera.angleX * M_PI / 180.0f;
        float radY = camera.angleY * M_PI / 180.0f;
        float camX = -camera.distance * cos(radY) * sin(radX);
        float camY = camera.distance * sin(radY);
        float camZ = camera.distance * cos(radY) * cos(radX);
        std::cout << camera.angleX << " " << camera.angleY << std::endl;
        gluLookAt(camX, camY, camZ, 0, 0, 0, 0, 1, 0);

        DrawOctahedron();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}
