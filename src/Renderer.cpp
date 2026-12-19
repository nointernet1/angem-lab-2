#include "Renderer.h"
#include <algorithm> // Для std::swap, обмена значений местами.
#include <cmath>
#include <cstdlib> // Для std::abs, вычисления модуля целого числа.
#include <vector>

// Преобразование одной трёхмерной вершины куба в двумерную точку на изображении.
bool transformVertexToScreen(const Vector3& vertex,
    const Matrix4x4& model, const Matrix4x4& view,
    const Matrix4x4& projection, int width, int height, Point& result) {

    Vector4 point = {vertex.x, vertex.y, vertex.z, 1.0};

    Vector4 world = multiplyMatrixVector(model, point);
    Vector4 camera = multiplyMatrixVector(view, world);
    Vector4 clip = multiplyMatrixVector(projection, camera);

    if (clip.w <= 0.000001) return false;

    double ndcX = clip.x / clip.w;
    double ndcY = clip.y / clip.w;

    result.x = static_cast<int>((ndcX + 1.0) * 0.5 * (width - 1));
    result.y = static_cast<int>((1.0 - ndcY) * 0.5 * (height - 1));
    return true;
}

// Проверяем, находится ли пиксель внутри границ изображения.
bool isInsideFrame(const FrameBuffer& frame, int x, int y) {
    return x >= 0 && x < frame.width && y >= 0 && y < frame.height;
}

void drawLineBresenham(FrameBuffer& frame, Point startPoint, Point endPoint) {
    int deltaX = std::abs(endPoint.x - startPoint.x);
    int deltaY = std::abs(endPoint.y - startPoint.y);

    bool steep = deltaY > deltaX;
    if (steep) {
        std::swap(startPoint.x, startPoint.y);
        std::swap(endPoint.x, endPoint.y);
    }

    if (startPoint.x > endPoint.x) std::swap(startPoint, endPoint);

    deltaX = endPoint.x - startPoint.x;
    deltaY = std::abs(endPoint.y - startPoint.y);

    int yStep = (startPoint.y < endPoint.y) ? 1 : -1;
    int error = 2 * deltaY - deltaX;
    int currentY = startPoint.y;

    for (int currentX = startPoint.x; currentX <= endPoint.x; currentX++) {
        int pixelX = steep ? currentY : currentX;
        int pixelY = steep ? currentX : currentY;

        if (isInsideFrame(frame, pixelX, pixelY))
            frame.pixels[pixelY][pixelX] = '#';

        if (error >= 0) {
            currentY += yStep;
            error -= 2 * deltaX;
        }
        error += 2 * deltaY;
    }
}

// Рисуем каркас куба в одном кадре.
// 1. Преобразуем все 8 трёхмерных вершин куба в двумерные экранные точки.
// 2. Соединяем эти точки 12 отрезками с помощью алгоритма Брезенхэма.
void renderWireframeCube(const Mesh& cube, const Matrix4x4& model,
    const Matrix4x4& view, const Matrix4x4& projection, FrameBuffer& frame) {

    std::vector<Point> screenVertices(cube.vertices.size());
    std::vector<bool> visible(cube.vertices.size(), false);

    for (std::size_t i = 0; i < cube.vertices.size(); i++) {
        visible[i] = transformVertexToScreen(
            cube.vertices[i].position, model, view, projection,
            frame.width, frame.height, screenVertices[i]);
    }

    for (const Edge& edge : cube.edges) {
        if (visible[edge.first] && visible[edge.second]) {
            drawLineBresenham(frame, screenVertices[edge.first], screenVertices[edge.second]);
        }
    }
}
