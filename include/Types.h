#pragma once
#include <vector>

struct Vector3 { double x, y, z; };
struct Vertex { Vector3 position; Vector3 normal; };
struct Triangle { int a, b, c; };
struct Edge { int first, second; };

struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<Triangle> triangles;
    std::vector<Edge> edges;
};

struct Point { int x, y; };
