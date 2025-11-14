#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <GL/glu.h>
#include <cmath>
#include <ctime>

const int MAZE_SIZE = 16;
const float BLOCK_SIZE = 1.0f;
const float PLAYER_SPEED_ROTATION = 2.5f;
const float PLAYER_SPEED = 2.5f;

//сделать разные виды стен
//и разные стороны куба, разного цвета
//настроить параметры коллизии тк чтобы стены не просвечивали
struct Player
{
    float x, y, z;
    float angle;
};

//сделать возможность задавать карту самому, добавть ооп

void InitMaze(bool (&maze)[MAZE_SIZE][MAZE_SIZE])
{
    srand(time(0));
    for (int y = 0; y < MAZE_SIZE; y++)
    {
        for (int x = 0; x < MAZE_SIZE; x++)
        {
            if (x == 0 || y == 0 || x == MAZE_SIZE - 1 || y == MAZE_SIZE - 1)
                maze[y][x] = true;
            else
                maze[y][x] = (rand() % 5 == 0);
        }
    }
    maze[1][1] = false;
}

bool CanMoveTo(float x, float z, bool (&maze)[MAZE_SIZE][MAZE_SIZE])
{
    int gridX = int(x / BLOCK_SIZE);
    int gridZ = int(z / BLOCK_SIZE);
    if (gridX < 0 || gridZ < 0 || gridX >= MAZE_SIZE || gridZ >= MAZE_SIZE)
        return false;
    return !maze[gridZ][gridX];
}

void DrawCube(float x, float y, float z, float r, float g, float b)
{
    float hs = BLOCK_SIZE / 2.0f;
    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(x + hs, y + hs, z + hs);

    glBegin(GL_QUADS);

    glVertex3f(-hs, -hs, hs);
    glVertex3f(hs, -hs, hs);
    glVertex3f(hs, hs, hs);
    glVertex3f(-hs, hs, hs);

    glVertex3f(hs, -hs, -hs);
    glVertex3f(-hs, -hs, -hs);
    glVertex3f(-hs, hs, -hs);
    glVertex3f(hs, hs, -hs);

    glVertex3f(-hs, -hs, -hs);
    glVertex3f(-hs, -hs, hs);
    glVertex3f(-hs, hs, hs);
    glVertex3f(-hs, hs, -hs);

    glVertex3f(hs, -hs, hs);
    glVertex3f(hs, -hs, -hs);
    glVertex3f(hs, hs, -hs);
    glVertex3f(hs, hs, hs);

    glVertex3f(-hs, hs, hs);
    glVertex3f(hs, hs, hs);
    glVertex3f(hs, hs, -hs);
    glVertex3f(-hs, hs, -hs);

    glVertex3f(-hs, -hs, -hs);
    glVertex3f(hs, -hs, -hs);
    glVertex3f(hs, -hs, hs);
    glVertex3f(-hs, -hs, hs);

    glEnd();
    glPopMatrix();
}

void DrawMaze(bool (&maze)[MAZE_SIZE][MAZE_SIZE])
{
    for (int y = 0; y < MAZE_SIZE; y++)
    {
        for (int x = 0; x < MAZE_SIZE; x++)
        {
            if (maze[y][x])
            {
                DrawCube(x * BLOCK_SIZE, 0, y * BLOCK_SIZE, 1.0f, 0.7f, 0.7f);
            }
        }
    }

    glColor3f(0.4f, 0.4f, 0.4f);
    glBegin(GL_QUADS);
    glVertex3f(0, 0, 0);
    glVertex3f(MAZE_SIZE, 0, 0);
    glVertex3f(MAZE_SIZE, 0, MAZE_SIZE);
    glVertex3f(0, 0, MAZE_SIZE);
    glEnd();

    glColor3f(0.6f, 0.8f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(0, 1.0f, 0);
    glVertex3f(MAZE_SIZE, 1.0f, 0);
    glVertex3f(MAZE_SIZE, 1.0f, MAZE_SIZE);
    glVertex3f(0, 1.0f, MAZE_SIZE);
    glEnd();
}

void ProcessInput(GLFWwindow* window, float deltaTime, Player &player, bool (&maze)[MAZE_SIZE][MAZE_SIZE])
{
    float speed = PLAYER_SPEED * deltaTime;
    float dx = cosf(player.angle) * speed;
    float dz = sinf(player.angle) * speed;

    float nextX = player.x;
    float nextZ = player.z;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        nextX += dx;
        nextZ += dz;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        nextX -= dx;
        nextZ -= dz;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        player.angle -= PLAYER_SPEED_ROTATION * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        player.angle += PLAYER_SPEED_ROTATION * deltaTime;

    if (CanMoveTo(nextX, nextZ, maze))
    {
        player.x = nextX;
        player.z = nextZ;
    }
}

void FramebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(70.0, (double)width / (double)height, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void SetOrthoProjection(int width, int height)
{
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, width, 0, height);  // Ортографическая проекция
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);        // Не нужен z-тест для 2D
}

void RestorePerspectiveProjection()
{
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

void DrawMinimap(bool (&maze)[MAZE_SIZE][MAZE_SIZE], Player &player, int screenWidth, int screenHeight)
{
    int mapSizePx = 200;
    float cellSize = (float)mapSizePx / MAZE_SIZE;

    glBegin(GL_QUADS);
    for (int y = 0; y < MAZE_SIZE; y++)
    {
        for (int x = 0; x < MAZE_SIZE; x++)
        {
            if (maze[y][x])
                glColor3f(0.6f, 0.2f, 0.2f);  // стены
            else
                glColor3f(0.9f, 0.9f, 0.9f);  // проходы

            float xpos = x * cellSize;
            float ypos = screenHeight - mapSizePx + y * cellSize;

            glVertex2f(xpos, ypos);
            glVertex2f(xpos + cellSize, ypos);
            glVertex2f(xpos + cellSize, ypos + cellSize);
            glVertex2f(xpos, ypos + cellSize);
        }
    }
    glEnd();

    float px = player.x / BLOCK_SIZE * cellSize;
    float py = screenHeight - mapSizePx + (player.z / BLOCK_SIZE) * cellSize;

    glColor3f(0.0f, 0.0f, 1.0f);

    float r = cellSize * 0.3f;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(px, py);
    for (int i = 0; i <= 12; i++)
    {
        float angle = i / 12.0f * 2 * 3.14159f;
        glVertex2f(px + cosf(angle) * r, py + sinf(angle) * r);
    }
    glEnd();
}



int main()
{
    if (!glfwInit()) return -1;

    GLFWwindow* window = glfwCreateWindow(1600, 1200, "Maze", nullptr, nullptr);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glewInit();
    glfwSetFramebufferSizeCallback(window, FramebufferSizeCallback);


    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    gluPerspective(70.0, 800.0 / 600.0, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);


    bool maze[MAZE_SIZE][MAZE_SIZE] = { 0 };

    InitMaze(maze);
    Player player = { 1.5f, 0.0f, 1.5f, 0.0f };

    float lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {
        float currentTime = glfwGetTime();
        float deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        ProcessInput(window, deltaTime, player, maze);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glLoadIdentity();

        float camX = player.x;
        float camY = 0.5f;
        float camZ = player.z;

        float dirX = camX + cosf(player.angle);
        float dirZ = camZ + sinf(player.angle);

        gluLookAt(camX, camY, camZ,
                  dirX, camY, dirZ,
                  0.0f, 1.0f, 0.0f);

        DrawMaze(maze);

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);

        SetOrthoProjection(width, height);
        DrawMinimap(maze, player, width, height);
        RestorePerspectiveProjection();


        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
