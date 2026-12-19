#include "Matrix4x4.h"
#include "Constants.h"
#include <cmath>

// Создание единичной матрицы. 
Matrix4x4 identityMatrix() {
    Matrix4x4 matrix;
    for (int i = 0; i < 4; i++) matrix.values[i][i] = 1.0;
    return matrix;
}

// Умножение матрицы на вектор.
Vector4 multiplyMatrixVector(const Matrix4x4& matrix, const Vector4& vector) {
    Vector4 result{};
    result.x = matrix.values[0][0] * vector.x + matrix.values[0][1] * vector.y +
               matrix.values[0][2] * vector.z + matrix.values[0][3] * vector.w;
    result.y = matrix.values[1][0] * vector.x + matrix.values[1][1] * vector.y +
               matrix.values[1][2] * vector.z + matrix.values[1][3] * vector.w;
    result.z = matrix.values[2][0] * vector.x + matrix.values[2][1] * vector.y +
               matrix.values[2][2] * vector.z + matrix.values[2][3] * vector.w;
    result.w = matrix.values[3][0] * vector.x + matrix.values[3][1] * vector.y +
               matrix.values[3][2] * vector.z + matrix.values[3][3] * vector.w;
    return result;
}

Matrix4x4 multiplyMatrices(const Matrix4x4& first, const Matrix4x4& second) {
    Matrix4x4 result;
    for (int row = 0; row < 4; row++)
        for (int column = 0; column < 4; column++)
            for (int k = 0; k < 4; k++)
                result.values[row][column] += first.values[row][k] * second.values[k][column];
    return result;
}

// Матрица поворота по OY.
Matrix4x4 rotationYMatrix(double angle) {
    Matrix4x4 matrix;
    double cosine = std::cos(angle);
    double sine = std::sin(angle);
    matrix.values[0][0] = cosine;
    matrix.values[0][2] = sine;
    matrix.values[1][1] = 1.0;
    matrix.values[2][0] = -sine;
    matrix.values[2][2] = cosine;
    matrix.values[3][3] = 1.0;
    return matrix;
}

Matrix4x4 viewMatrix() {
    Matrix4x4 matrix = identityMatrix();
    matrix.values[2][3] = -CAMERA_DISTANCE;
    return matrix;
}

Matrix4x4 projectionMatrix(double thetaDegrees, double aspect,
                           double nearPlane, double farPlane) {
    Matrix4x4 matrix;
    double theta = thetaDegrees * PI / 180.0;
    double tanHalfFov = std::tan(theta / 2.0);

    matrix.values[0][0] = 1.0 / (aspect * tanHalfFov);
    matrix.values[1][1] = 1.0 / tanHalfFov;
    matrix.values[2][2] = -(farPlane + nearPlane) / (farPlane - nearPlane);
    matrix.values[2][3] = -(2.0 * farPlane * nearPlane) / (farPlane - nearPlane);
    matrix.values[3][2] = -1.0;
    return matrix;
}
