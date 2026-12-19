#pragma once // Один раз файл подключается.
// Constexpr указывает, что значение должно быть известно на этапе компиляции и не может изменяться.
constexpr double PI = 3.14159265358979323846;
constexpr int IMAGE_WIDTH = 800;
constexpr int IMAGE_HEIGHT = 600;
constexpr int FRAME_COUNT = 72;
constexpr double ROTATION_STEP_DEGREES = 5.0;
constexpr double FIELD_OF_VIEW = 60.0; // Угол обзора камеры.
constexpr double NEAR_PLANE = 0.1;
constexpr double FAR_PLANE = 100.0;
constexpr double CAMERA_DISTANCE = 7.0;
