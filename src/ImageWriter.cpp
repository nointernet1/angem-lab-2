#include "ImageWriter.h"
#include <fstream>
#include <iostream>

bool saveFramePPM(const FrameBuffer& frame, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Could not create file: " << filename << '\n';
        return false;
    }

    file << "P3\n";
    file << frame.width << ' ' << frame.height << '\n';
    file << "255\n";

    for (int y = 0; y < frame.height; y++) {
        for (int x = 0; x < frame.width; x++) {
            if (frame.pixels[y][x] == '#') file << "0 0 0 ";
            else file << "255 255 255 ";
        }
        file << '\n';
    }

    return file.good();
}
