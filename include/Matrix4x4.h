#pragma once
#include "Types.h"

struct Matrix4x4 { double values[4][4] = {}; };
struct Vector4 { double x, y, z, w; };

Matrix4x4 identityMatrix();
Vector4 multiplyMatrixVector(const Matrix4x4& matrix, const Vector4& vector);
Matrix4x4 multiplyMatrices(const Matrix4x4& first, const Matrix4x4& second);
Matrix4x4 rotationYMatrix(double angle);
Matrix4x4 viewMatrix();
Matrix4x4 projectionMatrix(double thetaDegrees, double aspect, double nearPlane, double farPlane);
