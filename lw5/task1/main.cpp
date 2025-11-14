#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <GL/glu.h>
#include <cmath>
#include <iostream>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"


const int MAZE_SIZE = 16;
const float BLOCK_SIZE = 1.0f;
const float PLAYER_SPEED = 2.5f;
const float PLAYER_ROTATION_SPEED = 2.5f;
const float PLAYER_RADIUS = 0.2f;



GLuint LoadTexture(const char* path)
{
    GLuint tex;
    int width, height, channels;
    unsigned char* data = stbi_load(path, &width, &height, &channels, 0);
    if (!data)
    {
        std::cerr << "Failed to load texture: " << path << std::endl;
        return 0;
    }

    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);

    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);
    return tex;
}

class Maze
{
public:
    bool grid[MAZE_SIZE][MAZE_SIZE]{};
    GLuint wallTex = 0;
    GLuint floorTex = 0;
    GLuint ceilTex = 0;

    Maze()
    {
        Generate();
    }

    void Generate()
    {
        const char* map[MAZE_SIZE] = {
                "################",
                "...............#",
                "#.######.#######",
                "#......#.......#",
                "######.#.#####.#",
                "#......#.....#.#",
                "#.#######.#.#.#.",
                "#.#.....#.#.#.#.",
                "#.#.###.#.#.#.#.",
                "#.#.#.#.#.#.#.#.",
                "#...#.#.#...#.#.",
                "###.#.#.#####.#.",
                "#...#.#.......#.",
                "#.###.#########.",
                "#..............#",
                "################"
        };

        for (int y = 0; y < MAZE_SIZE; y++)
        {
            for (int x = 0; x < MAZE_SIZE; x++)
            {
                grid[y][x] = (map[y][x] == '#');
            }
        }
    }

    [[nodiscard]] bool CanMoveTo(float x, float z) const
    {
        float r = PLAYER_RADIUS;

        int minX = int((x - r) / BLOCK_SIZE);
        int maxX = int((x + r) / BLOCK_SIZE);
        int minZ = int((z - r) / BLOCK_SIZE);
        int maxZ = int((z + r) / BLOCK_SIZE);

        for (int gx = minX; gx <= maxX; gx++)
        {
            for (int gz = minZ; gz <= maxZ; gz++)
            {
                if (gx < 0 || gz < 0 || gx >= MAZE_SIZE || gz >= MAZE_SIZE)
                    return false;
                if (grid[gz][gx])
                    return false;
            }
        }
        return true;
    }


    void LoadTextures()
    {
        wallTex = LoadTexture("./wall.png");
        floorTex = LoadTexture("./floor.png");
        ceilTex = LoadTexture("./ceiling.png");
    }

    void Draw() const
    {
        glColor3f(1.0f, 1.0f, 1.0f);
        glEnable(GL_TEXTURE_2D);
        for (int y = 0; y < MAZE_SIZE; y++)
        {
            for (int x = 0; x < MAZE_SIZE; x++)
            {
                if (grid[y][x])
                    DrawCube(x * BLOCK_SIZE, 0, y * BLOCK_SIZE, wallTex);
            }
        }
        glDisable(GL_TEXTURE_2D);

        // Floor
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, floorTex);
        glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(0, 0, 0);
        glTexCoord2f(MAZE_SIZE, 0); glVertex3f(MAZE_SIZE, 0, 0);
        glTexCoord2f(MAZE_SIZE, MAZE_SIZE); glVertex3f(MAZE_SIZE, 0, MAZE_SIZE);
        glTexCoord2f(0, MAZE_SIZE); glVertex3f(0, 0, MAZE_SIZE);
        glEnd();

        // Ceiling
        glColor3f(0.6f, 0.8f, 1.0f);
        glBegin(GL_QUADS);
        glVertex3f(0, 1.0f, 0);
        glVertex3f(MAZE_SIZE, 1.0f, 0);
        glVertex3f(MAZE_SIZE, 1.0f, MAZE_SIZE);
        glVertex3f(0, 1.0f, MAZE_SIZE);
        glEnd();
    }

private:
    static void DrawCube(float x, float y, float z, GLuint textureID)
    {
        float hs = BLOCK_SIZE / 2.0f;

        glBindTexture(GL_TEXTURE_2D, textureID);

        glPushMatrix();
        glTranslatef(x + hs, y + hs, z + hs);
        glBegin(GL_QUADS);

        // Front
        glTexCoord2f(0, 0); glVertex3f(-hs, -hs,  hs);
        glTexCoord2f(1, 0); glVertex3f( hs, -hs,  hs);
        glTexCoord2f(1, 1); glVertex3f( hs,  hs,  hs);
        glTexCoord2f(0, 1); glVertex3f(-hs,  hs,  hs);

        // Back
        glTexCoord2f(0, 0); glVertex3f( hs, -hs, -hs);
        glTexCoord2f(1, 0); glVertex3f(-hs, -hs, -hs);
        glTexCoord2f(1, 1); glVertex3f(-hs,  hs, -hs);
        glTexCoord2f(0, 1); glVertex3f( hs,  hs, -hs);

        // Left
        glTexCoord2f(0, 0); glVertex3f(-hs, -hs, -hs);
        glTexCoord2f(1, 0); glVertex3f(-hs, -hs,  hs);
        glTexCoord2f(1, 1); glVertex3f(-hs,  hs,  hs);
        glTexCoord2f(0, 1); glVertex3f(-hs,  hs, -hs);

        // Right
        glTexCoord2f(0, 0); glVertex3f( hs, -hs,  hs);
        glTexCoord2f(1, 0); glVertex3f( hs, -hs, -hs);
        glTexCoord2f(1, 1); glVertex3f( hs,  hs, -hs);
        glTexCoord2f(0, 1); glVertex3f( hs,  hs,  hs);

        // Top
        glTexCoord2f(0, 0); glVertex3f(-hs,  hs,  hs);
        glTexCoord2f(1, 0); glVertex3f( hs,  hs,  hs);
        glTexCoord2f(1, 1); glVertex3f( hs,  hs, -hs);
        glTexCoord2f(0, 1); glVertex3f(-hs,  hs, -hs);

        // Bottom
        glTexCoord2f(0, 0); glVertex3f(-hs, -hs, -hs);
        glTexCoord2f(1, 0); glVertex3f( hs, -hs, -hs);
        glTexCoord2f(1, 1); glVertex3f( hs, -hs,  hs);
        glTexCoord2f(0, 1); glVertex3f(-hs, -hs,  hs);

        glEnd();
        glPopMatrix();
    }

};

class Player
{
public:
    float x, y, z, angle;

    Player() : x(1.5f), y(0.0f), z(1.5f), angle(0.0f) {}

    void Update(GLFWwindow* window, float deltaTime, const Maze& maze)
    {
        float speed = PLAYER_SPEED * deltaTime;
        float dx = cosf(angle) * speed;
        float dz = sinf(angle) * speed;

        float nextX = x, nextZ = z;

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
            angle -= PLAYER_ROTATION_SPEED * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            angle += PLAYER_ROTATION_SPEED * deltaTime;

        if (maze.CanMoveTo(nextX, nextZ))
        {
            x = nextX;
            z = nextZ;
        }
        if (maze.CanMoveTo(nextX, z)) x = nextX;
        if (maze.CanMoveTo(x, nextZ)) z = nextZ;
    }

    void SetCamera() const
    {
        float camX = x;
        float camY = 0.5f;
        float camZ = z;
        float dirX = camX + cosf(angle);
        float dirZ = camZ + sinf(angle);

        gluLookAt(camX, camY, camZ, dirX, camY, dirZ, 0.0f, 1.0f, 0.0f);
    }

    void DrawMinimap(int screenWidth, int screenHeight) const
    {
        int mapSizePx = 200;
        float cellSize = (float)mapSizePx / MAZE_SIZE;

        float px = x / BLOCK_SIZE * cellSize;
        float py = screenHeight - mapSizePx + (z / BLOCK_SIZE) * cellSize;

        glColor3f(0.0f, 0.0f, 1.0f);
        float r = cellSize * 0.3f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(px, py);
        for (int i = 0; i <= 12; ++i) {
            float a = i / 12.0f * 2 * M_PI;
            glVertex2f(px + cosf(a) * r, py + sinf(a) * r);
        }
        glEnd();
    }
};

class Game
{
public:
    Game() : window(nullptr), lastTime(0.0f) {}

    bool Init()
    {
        if (!glfwInit()) return false;
        window = glfwCreateWindow(1600, 1200, "Maze", nullptr, nullptr);
        if (!window)
        {
            glfwTerminate();
            return false;
        }
        glfwMakeContextCurrent(window);
        glewInit();
        glfwSetFramebufferSizeCallback(window, FramebufferSizeCallback);

        glEnable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        gluPerspective(70.0, 4.0 / 3.0, 0.1, 100.0);
        glMatrixMode(GL_MODELVIEW);
        maze.LoadTextures();

        return true;
    }

    void Run()
    {
        while (!glfwWindowShouldClose(window))
        {
            float currentTime = glfwGetTime();
            float deltaTime = currentTime - lastTime;
            lastTime = currentTime;

            player.Update(window, deltaTime, maze);

            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            glLoadIdentity();
            player.SetCamera();
            maze.Draw();

            int width, height;
            glfwGetFramebufferSize(window, &width, &height);
            SetOrthoProjection(width, height);
            DrawMinimap(width, height);
            RestorePerspectiveProjection();

            glfwSwapBuffers(window);
            glfwPollEvents();
        }

        glfwTerminate();
    }

private:
    GLFWwindow* window;
    Maze maze;
    Player player;
    float lastTime;

    static void FramebufferSizeCallback(GLFWwindow*, int width, int height)
    {
        if (height == 0) height = 1;
        glViewport(0, 0, width, height);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(70.0, (double)width / height, 0.1, 100.0);
        glMatrixMode(GL_MODELVIEW);
    }

    static void SetOrthoProjection(int width, int height)
    {
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluOrtho2D(0, width, 0, height);
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        glDisable(GL_DEPTH_TEST);
    }

    static void RestorePerspectiveProjection()
    {
        glEnable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
    }

    void DrawMinimap(int width, int height)
    {
        int mapSizePx = 200;
        float cellSize = (float)mapSizePx / MAZE_SIZE;

        glBegin(GL_QUADS);
        for (int y = 0; y < MAZE_SIZE; y++)
        {
            for (int x = 0; x < MAZE_SIZE; x++)
            {
                if (maze.grid[y][x])
                    glColor3f(0.6f, 0.2f, 0.2f);
                else
                    glColor3f(0.9f, 0.9f, 0.9f);

                float xpos = x * cellSize;
                float ypos = height - mapSizePx + y * cellSize;

                glVertex2f(xpos, ypos);
                glVertex2f(xpos + cellSize, ypos);
                glVertex2f(xpos + cellSize, ypos + cellSize);
                glVertex2f(xpos, ypos + cellSize);
            }
        }
        glEnd();

        player.DrawMinimap(width, height);
    }
};

int main()
{
    Game game;
    if (game.Init())
    {
        game.Run();
    }
    return 0;
}
