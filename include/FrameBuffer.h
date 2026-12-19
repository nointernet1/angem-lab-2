#pragma once
#include <vector>

// Структура, представляющая буфер изображения.
struct FrameBuffer {
    int width;
    int height;
    std::vector<std::vector<char>> pixels;

    FrameBuffer(int w, int h)
        : width(w), height(h), pixels(h, std::vector<char>(w, '.')) {}
};
