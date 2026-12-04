#include "Transformations.h"
#include <cmath>

constexpr float PI = 3.14159265f;

Point2D MatrixMultiply(const Matrix& M, const Point2D& P)
{
    float point[3] = {P.x, P.y, 1};

    float result[3] = {0, 0, 0};

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            result[i] += M.m[i][j] * point[j];
        }
    }

    Point2D newPoint;

    newPoint.x = result[0];
    newPoint.y = result[1];

    return newPoint;
}

Matrix MatrixMultiply(const Matrix& A, const Matrix& B)
{
    Matrix result = {};

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                result.m[i][j] += A.m[i][k] * B.m[k][j];
            }
        }
    }

    return result;
}

Matrix Translation(float tx, float ty)
{
    Matrix M = {};

    M.m[0][0] = 1;
    M.m[0][1] = 0;
    M.m[0][2] = tx;

    M.m[1][0] = 0;
    M.m[1][1] = 1;
    M.m[1][2] = ty;

    M.m[2][0] = 0;
    M.m[2][1] = 0;
    M.m[2][2] = 1;

    return M;
}

Matrix Rotation(float angle)
{
    float radian = angle * PI / 180.0f;

    Matrix M = {};

    M.m[0][0] = cos(radian);
    M.m[0][1] = -sin(radian);
    M.m[0][2] = 0;

    M.m[1][0] = sin(radian);
    M.m[1][1] = cos(radian);
    M.m[1][2] = 0;

    M.m[2][0] = 0;
    M.m[2][1] = 0;
    M.m[2][2] = 1;

    return M;
}

Matrix Scaling(float sx, float sy)
{
    Matrix M = {};

    M.m[0][0] = sx;
    M.m[1][1] = sy;
    M.m[2][2] = 1;

    return M;
}