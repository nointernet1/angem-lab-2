#include <iostream>
#include <filesystem>
#include <string>

#include "Constants.h"
#include "Geometry.h"
#include "Matrix4x4.h"
#include "FrameBuffer.h"
#include "Renderer.h"
#include "ImageWriter.h"

int main() {
    try {
        std::filesystem::create_directories("output");

        Mesh cube = createCube();
        Matrix4x4 view = viewMatrix();

        double aspect = static_cast<double>(IMAGE_WIDTH) / IMAGE_HEIGHT;
        Matrix4x4 projection = projectionMatrix(
            FIELD_OF_VIEW, aspect, NEAR_PLANE, FAR_PLANE
        );

        for (int frameNumber = 0; frameNumber < FRAME_COUNT; frameNumber++) {
            double angleDegrees = frameNumber * ROTATION_STEP_DEGREES;
            double angleRadians = angleDegrees * PI / 180.0;

            Matrix4x4 model = rotationYMatrix(angleRadians);
            FrameBuffer frame(IMAGE_WIDTH, IMAGE_HEIGHT);

            renderWireframeCube(cube, model, view, projection, frame);

            std::string filename = "output/frame_";
            filename += (frameNumber + 1 < 10) ? "00" :
                        (frameNumber + 1 < 100) ? "0" : "";
            filename += std::to_string(frameNumber + 1);
            filename += ".ppm";

            if (!saveFramePPM(frame, filename)) return 1;

            std::cout << "Saved frame " << (frameNumber + 1)
                      << " of " << FRAME_COUNT << ": " << filename << '\n';
        }

        std::cout << "Done. Frames are saved in output.\n";
        std::cout << "Use the FFmpeg command in README.md to create the GIF.\n";
    }
    catch (const std::exception& error) {
        std::cerr << "Program error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
