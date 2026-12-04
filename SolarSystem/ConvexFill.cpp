#include <GL/freeglut.h>
#include <vector>
#include <climits>
#include <cmath>
#include "ConvexFill.h"

void scanEdge(Point v1, Point v2, std::vector<int>& xmin, std::vector<int>& xmax)
{
    if (v1.y == v2.y)
        return;

    if (v1.y > v2.y)
    {
        Point temp = v1;
        v1 = v2;
        v2 = temp;
    }

    float m = float(v2.x - v1.x) / (v2.y - v1.y);

    float x = float(v1.x);
    int y = v1.y;

    while (y < v2.y)
    {
        int row = y + 400;

        if (row >= 0 && row < (int)xmin.size())
        {
            if (x < xmin[row])
                xmin[row] = (int)ceil(x);

            if (x > xmax[row])
                xmax[row] = (int)floor(x);
        }

        y++;
        x += m;
    }
}

void ConvexFill(Point polygon[], int n)
{
    const int MAXENTRIES = 800;

    std::vector<int> xmin(MAXENTRIES, INT_MAX);
    std::vector<int> xmax(MAXENTRIES, INT_MIN);

    for (int i = 0; i < n; i++)
    {
        Point v1 = polygon[i];
        Point v2 = polygon[(i + 1) % n];

        scanEdge(v1, v2, xmin, xmax);
    }

    
    glBegin(GL_LINES);

    for (int y = 0; y < MAXENTRIES; y++)
    {
        if (xmin[y] < xmax[y])
        {
            glVertex2i(xmin[y], y - 400);
            glVertex2i(xmax[y], y - 400);
        }
    }

    glEnd();
}