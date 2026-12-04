#include <GL/freeglut.h>
#include "Ellipse.h"

void DrawEllipsePoints(int xc, int yc, int x, int y)
{
    glBegin(GL_POINTS);

    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);

    glEnd();
}

void DrawEllipse(int xc, int yc, int a, int b)
{
    int x = 0;
    int y = b;

    int a2 = a * a;
    int b2 = b * b;

   
    float D = 4 * b2 - 4 * a2 * b + a2;
	
    // Region 1
    while (b2 * x <= a2 * y)
    {
        DrawEllipsePoints(xc, yc, x, y);

        if (D < 0)
        {
            D = D + 4 * b2 * (2 * x + 3);
            x++;
        }
        else
        {
            D = D + 4 * b2 * (2 * x + 3)
                + 4 * a2 * (-2 * y + 2);

            x++;
            y--;
        }
    }

    // Region 2
    D = b2 * (2 * x + 1) * (2 * x + 1)
        + 4 * a2 * (y - 1) * (y - 1)
        - 4 * a2 * b2;

    while (y >= 0)
    {
        DrawEllipsePoints(xc, yc, x, y);

        if (D > 0)
        {
            D = D + 4 * a2 * (-2 * y + 3);
            y--;
        }
        else
        {
            D = D + 4 * b2 * (2 * x + 2)
                + 4 * a2 * (-2 * y + 3);

            x++;
            y--;
        }
    }
}