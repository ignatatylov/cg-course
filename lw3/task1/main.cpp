#include <GL/glut.h>
#include <cmath>
#include <vector>

//не использовать глобальные переменные
const float A = 1.0f, B = 0.2f;
const int NUM_POINTS = 500;
const float THETA_MIN = 0.0f, THETA_MAX = 10 * M_PI;
float aspectRatio = 1.0f;

std::vector<std::pair<float, float>> GenerateGraphPoints()
{
    std::vector<std::pair<float, float>> points;
    float step = (THETA_MAX - THETA_MIN) / (NUM_POINTS - 1);
    for (int i = 0; i < NUM_POINTS; i++)
    {
        float theta = THETA_MIN + i * step;
        float r = A * std::exp(B * theta);
        float x = r * std::cos(theta);
        float y = r * std::sin(theta);
        points.emplace_back(x, y);
    }
    return points;
}

//разбить на классы
void DrawAxes()
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
    glVertex2f(-10.0f, 0.0f);
    glVertex2f(10.0f, 0.0f);
    glVertex2f(0.0f, -10.0f);
    glVertex2f(0.0f, 10.0f);
    glEnd();

    float tickSize = 0.2f;
    for (int i = -10; i <= 10; i++)
    {
        if (i == 0) continue;
        glBegin(GL_LINES);
        glVertex2f(i, -tickSize);
        glVertex2f(i, tickSize);
        glVertex2f(-tickSize, i);
        glVertex2f(tickSize, i);
        glEnd();
    }

    glBegin(GL_TRIANGLES);
    glVertex2f(10.2f, 0.0f);
    glVertex2f(9.8f, 0.2f);
    glVertex2f(9.8f, -0.2f);

    glVertex2f(0.0f, 10.2f);
    glVertex2f(0.2f, 9.8f);
    glVertex2f(-0.2f, 9.8f);
    glEnd();
}

void DrawGraph()
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_STRIP);
    for (const auto& point : GenerateGraphPoints())
    {
        glVertex2f(point.first, point.second);
    }
    glEnd();
}

void Display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    //применять к матрице проециорования, а не матрице моделирования вида
    //режимы матриц
    glLoadIdentity();
    glOrtho(-10.0 * aspectRatio, 10.0 * aspectRatio, -10.0, 10.0, -1.0, 1.0);
    DrawAxes();
    DrawGraph();
    glutSwapBuffers();
}

//выяснить почему при решейпе видна другая часть экрана
void Reshape(int w, int h)
{
    glViewport(0, 0, w, h);
    aspectRatio = static_cast<float>(w) / h;
    glutPostRedisplay();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Graph");
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glutDisplayFunc(Display);
    glutReshapeFunc(Reshape);
    glutMainLoop();
    return 0;
}
