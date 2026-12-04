#pragma once

struct Matrix
{
    float m[3][3];
};

struct Point2D
{
    float x;
    float y;
};

Matrix Translation(float tx, float ty);

Matrix Rotation(float angle);

Matrix Scaling(float sx, float sy);

Point2D MatrixMultiply(const Matrix& M, const Point2D& P);

Matrix MatrixMultiply(const Matrix& A, const Matrix& B);