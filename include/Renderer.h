#pragma once
#include "Types.h"
#include "Matrix4x4.h"
#include "FrameBuffer.h"

bool transformVertexToScreen(const Vector3& vertex,
    const Matrix4x4& model, const Matrix4x4& view,
    const Matrix4x4& projection, int width, int height, Point& result);

bool isInsideFrame(const FrameBuffer& frame, int x, int y);
void drawLineBresenham(FrameBuffer& frame, Point startPoint, Point endPoint);
void renderWireframeCube(const Mesh& cube, const Matrix4x4& model,
    const Matrix4x4& view, const Matrix4x4& projection, FrameBuffer& frame);
