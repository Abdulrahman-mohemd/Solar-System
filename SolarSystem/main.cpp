#include <GL/freeglut.h>
#include "ConvexFill.h"
#include "Circle.h"
#include <cmath>
#include "Ellipse.h"
#include "Transformations.h"

constexpr float PI = 3.14159265f;

struct Planet
{
    float angle;
    float speed;

    int orbitA;
    int orbitB;

    int radius;

    float r;
    float g;
    float b;
};

Planet Mercury =
{
    0.0f, 2.0f,
    150, 80,
    10,
    0.55f, 0.52f, 0.48f
};

Planet Venus =
{
    0.0f, 0.8f,
    200, 100,
    15,
    0.85f, 0.65f, 0.35f
};

Planet Earth =
{
    0.0f, 0.5f,
    250, 125,
    18,
    0.10f, 0.35f, 1.00f
};

Planet Mars =
{
    0.0f, 0.3f,
    300, 150,
    14,
    0.85f, 0.25f, 0.12f
};

struct Star
{
    int x;
    int y;
};

Star stars[] = {
    { -320, 180 },{ -250, 90 },{ -180, -150 },{ -100, 200 },
    { -50, -190 },{ 40, 180 },{ 120, -170 },{ 180, 190 },
    { 320, 100 },{ 330, -130 },{ -330, -80 },{ 250, 40 },
    { -280, -190 },{ 70, 100 },{ 290, -200 },

    { -300, 140 },{ -270, -40 },{ -230, 190 },{ -210, -100 },
    { -190, 40 },{ -160, 150 },{ -140, -210 },{ -110, 30 },
    { -80, 170 },{ -60, -80 },{ -30, 120 },{ 10, -210 },
    { 30, 40 },{ 60, -100 },{ 90, 210 },{ 110, 60 },
    { 140, -40 },{ 160, 140 },{ 190, -180 },{ 210, 100 },
    { 230, -110 },{ 260, 180 },{ 280, -50 },{ 310, 30 },
    { -340, 20 },{ -310, -170 },{ -220, 60 },{ -150, -30 },
    { -90, -120 },{ 50, 150 },{ 170, 20 },{ 240, 10 },
    { 300, -180 },{ -20, 210 }
};

void DrawStars()
{
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(2.0f);

    glBegin(GL_POINTS);

    const int STAR_COUNT = sizeof(stars) / sizeof(stars[0]);

    for (int i = 0; i < STAR_COUNT; i++)
    {
        glVertex2i(stars[i].x, stars[i].y);
    }

    glEnd();

    glPointSize(1.0f);
}

void DrawFilledPlanet(int xc, int yc, int radius)
{
    Point planet[360];

    for (int i = 0; i < 360; i++)
    {
        float angle = i * PI / 180.0f;

        planet[i].x = xc + (int)(radius * cos(angle));
        planet[i].y = yc + (int)(radius * sin(angle));
    }

    ConvexFill(planet, 360);

    DrawCircle(xc, yc, radius);
}

void DrawOrbitPlanet(const Planet& p)
{
    Point2D position = {(float)p.orbitA, 0.0f};

    const float ratio = (float) p.orbitB / p.orbitA;

    Matrix transform = MatrixMultiply(Scaling(1.0f, ratio), Rotation(p.angle));

    position = MatrixMultiply(transform, position);

    glColor3f(0.5f, 0.5f, 0.5f);
    DrawEllipse(0, 0, p.orbitA, p.orbitB);

    glColor3f(p.r, p.g, p.b);

    DrawFilledPlanet((int)position.x, (int)position.y, p.radius);
}

Planet* planets[] =
{
    &Mercury,
    &Venus,
    &Earth,
    &Mars
};

void DrawSun()
{
    Point sun[360];

    for (int i = 0; i < 360; i++)
    {
        float angle = i * PI / 180.0f;

        sun[i].x = (int)(80 * cos(angle));
        sun[i].y = (int)(80 * sin(angle));
    }

    glColor3f(1.0f, 0.8f, 0.0f);
    ConvexFill(sun, 360);

    glColor3f(1.0f, 1.0f, 0.0f);
    DrawCircle(0, 0, 80);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    DrawStars();

    DrawSun();

	for (Planet* p : planets)
	{
		DrawOrbitPlanet(*p);
	}

    glFlush();
}

void init()
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(-350, 350, -230, 230);
}

void update(int value)
{
  
    for (Planet* p : planets)
    {
        p->angle += p->speed;

        if (p->angle >= 360)
            p->angle -= 360;
    }

    glutPostRedisplay();
    glutTimerFunc(30, update, 0);
}


int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowSize(1200, 800);
    glutCreateWindow("Solar System");
    glutFullScreen();

    init();

    glutDisplayFunc(display);
    glutTimerFunc(30, update, 0);
    glutMainLoop();

    return 0;
}